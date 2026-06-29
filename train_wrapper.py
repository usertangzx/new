import argparse
import csv
import logging
import os
import random
import sys
import warnings
from pathlib import Path

import yaml

from db_utils import save_train_record

# 强制 Python 日志按 UTF-8 输出，配合 Qt 里的 QString::fromUtf8 解决中文乱码
if hasattr(sys.stdout, "reconfigure"):
    sys.stdout.reconfigure(encoding="utf-8")
if hasattr(sys.stderr, "reconfigure"):
    sys.stderr.reconfigure(encoding="utf-8")

# 强制禁用动态进度条，减少 Qt 日志框里的刷新字符
os.environ["TQDM_DISABLE"] = "1"

FLASH_ATTENTION_FALLBACK = (
    "FlashAttention is not available on this device. "
    "Using scaled_dot_product_attention instead"
)

IMAGE_SUFFIXES = {".jpg", ".jpeg", ".png", ".bmp", ".tif", ".tiff", ".webp"}


class _FlashAttentionFallbackFilter(logging.Filter):
    def filter(self, record):
        return FLASH_ATTENTION_FALLBACK not in record.getMessage()


# 过滤 FlashAttention 降级提示，只隐藏刷屏提示，不影响真正错误输出
warnings.filterwarnings(
    "ignore",
    message=r".*FlashAttention is not available on this device.*",
)
logging.getLogger().addFilter(_FlashAttentionFallbackFilter())
logging.getLogger("ultralytics").addFilter(_FlashAttentionFallbackFilter())

def _resolve_dataset_path(value, data_yaml_path, dataset_root):
    # 兼容绝对路径、相对路径，以及 YOLO 常见的 path + train 写法
    if not value or isinstance(value, list):
        return None

    path = Path(str(value))
    if path.is_absolute():
        return path

    base = Path(dataset_root) if dataset_root else data_yaml_path.parent
    if not base.is_absolute():
        base = data_yaml_path.parent / base

    return (base / path).resolve()


def _collect_images(image_dir):
    # 从一个图片文件夹里递归收集常见格式图片
    return sorted(
        path.resolve()
        for path in image_dir.rglob("*")
        if path.is_file() and path.suffix.lower() in IMAGE_SUFFIXES
    )


def _write_image_list(list_path, images):
    # Ultralytics 支持 txt 文件列表作为 train/val 数据源
    with list_path.open("w", encoding="utf-8") as file:
        for image_path in images:
            file.write(image_path.as_posix() + "\n")


def _count_images_from_value(value, data_yaml_path):
    if not value:
        return None

    path = Path(str(value))
    if not path.is_absolute():
        path = data_yaml_path.parent / path
    path = path.resolve()

    if path.is_file() and path.suffix.lower() == ".txt":
        with path.open("r", encoding="utf-8") as file:
            return sum(1 for line in file if line.strip())
    if path.is_dir():
        return len(_collect_images(path))
    return None


def get_dataset_image_counts(data_yaml):
    data_yaml_path = Path(data_yaml).resolve()
    with data_yaml_path.open("r", encoding="utf-8") as file:
        data_config = yaml.safe_load(file) or {}

    return (
        _count_images_from_value(data_config.get("train"), data_yaml_path),
        _count_images_from_value(data_config.get("val"), data_yaml_path),
    )


def _metric_value(metrics, *names):
    if not isinstance(metrics, dict):
        return None

    for name in names:
        value = metrics.get(name)
        if value is not None:
            try:
                return float(value)
            except (TypeError, ValueError):
                return None
    return None


def save_train_to_database(args, train_data_yaml, trainer):
    try:
        train_images, val_images = get_dataset_image_counts(train_data_yaml)
        save_dir = Path(getattr(trainer, "save_dir", "")).resolve()
        best_path = Path(getattr(trainer, "best", "")).resolve()
        metrics = getattr(trainer, "metrics", {}) or {}

        save_train_record(
            {
                "data_yaml": str(train_data_yaml),
                "epochs": args.epochs,
                "batch_size": args.batch,
                "imgsz": args.imgsz,
                "train_images": train_images,
                "val_images": val_images,
                "precision_value": _metric_value(metrics, "metrics/precision(B)", "precision"),
                "recall_value": _metric_value(metrics, "metrics/recall(B)", "recall"),
                "map50": _metric_value(metrics, "metrics/mAP50(B)", "map50"),
                "map50_95": _metric_value(metrics, "metrics/mAP50-95(B)", "map50_95"),
                "result_dir": str(save_dir) if str(save_dir) != "." else None,
                "best_pt_path": str(best_path) if str(best_path) != "." else None,
                "status": "success",
            }
        )
        print("[*] 训练记录已保存到 MySQL 数据库。")
    except Exception as db_error:
        print(f"[!] 训练记录保存数据库失败：{db_error}")


def generate_loss_curve(trainer):
    try:
        save_dir = Path(getattr(trainer, "save_dir", "")).resolve()
        results_csv = save_dir / "results.csv"
        if not results_csv.exists():
            print("[!] 未找到 results.csv，无法生成 loss 曲线。")
            return None

        epochs = []
        total_losses = []
        with results_csv.open("r", encoding="utf-8", newline="") as file:
            reader = csv.DictReader(file)
            for row in reader:
                clean_row = {key.strip(): value for key, value in row.items()}
                epoch = clean_row.get("epoch")
                loss_values = []
                for column in ("train/box_loss", "train/cls_loss", "train/dfl_loss"):
                    value = clean_row.get(column)
                    if value not in (None, ""):
                        loss_values.append(float(value))

                if epoch not in (None, "") and loss_values:
                    epochs.append(int(float(epoch)) + 1)
                    total_losses.append(sum(loss_values))

        if not epochs:
            print("[!] results.csv 中没有可绘制的 loss 数据。")
            return None

        import matplotlib
        matplotlib.use("Agg")
        import matplotlib.pyplot as plt

        loss_image = save_dir / "loss_curve.png"
        plt.figure(figsize=(6, 4), dpi=120)
        plt.plot(epochs, total_losses, marker="o", linewidth=2, color="#2563eb")
        plt.title("Training Loss")
        plt.xlabel("Epoch")
        plt.ylabel("box_loss + cls_loss + dfl_loss")
        plt.grid(True, linestyle="--", alpha=0.4)
        plt.tight_layout()
        plt.savefig(loss_image)
        plt.close()

        print(f"LOSS_CURVE_PATH: {loss_image}")
        return loss_image
    except Exception as curve_error:
        print(f"[!] loss 曲线生成失败：{curve_error}")
        return None


def build_autosplit_data_yaml(data_yaml):
    data_yaml_path = Path(data_yaml).resolve()
    with data_yaml_path.open("r", encoding="utf-8") as file:
        data_config = yaml.safe_load(file) or {}

    dataset_root = data_config.get("path")
    train_dir = _resolve_dataset_path(data_config.get("train"), data_yaml_path, dataset_root)
    val_dir = _resolve_dataset_path(data_config.get("val"), data_yaml_path, dataset_root)

    # 如果已经配置了独立验证集，就尊重原 yaml，不再自动划分
    if not train_dir or not train_dir.is_dir():
        return str(data_yaml_path)
    if val_dir and val_dir.exists() and val_dir.resolve() != train_dir.resolve():
        return str(data_yaml_path)

    images = _collect_images(train_dir)
    if not images:
        raise RuntimeError(f"No images found in training folder: {train_dir}")

    # 固定随机种子，保证每次划分可复现；默认 80% 训练、20% 验证
    random.Random(42).shuffle(images)
    if len(images) < 2:
        train_images = images
        val_images = images
        print("[!] 图片数量不足 2 张，训练集和验证集暂时使用同一张图片。")
    else:
        val_count = max(1, round(len(images) * 0.2))
        val_count = min(val_count, len(images) - 1)
        val_images = images[:val_count]
        train_images = images[val_count:]

    split_dir = Path("runs") / "autosplit"
    split_dir.mkdir(parents=True, exist_ok=True)

    train_list = split_dir / "train.txt"
    val_list = split_dir / "val.txt"
    autosplit_yaml = split_dir / "data.yaml"

    _write_image_list(train_list, train_images)
    _write_image_list(val_list, val_images)

    data_config["train"] = train_list.resolve().as_posix()
    data_config["val"] = val_list.resolve().as_posix()
    data_config.pop("path", None)

    with autosplit_yaml.open("w", encoding="utf-8") as file:
        yaml.safe_dump(data_config, file, allow_unicode=True, sort_keys=False)

    print(f"[*] 自动划分数据集完成：训练 {len(train_images)} 张，验证 {len(val_images)} 张")
    print(f"[*] 临时训练配置：{autosplit_yaml.resolve()}")
    return str(autosplit_yaml.resolve())


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--data", type=str, required=True)
    parser.add_argument("--epochs", type=int, default=100)
    parser.add_argument("--batch", type=int, default=8)
    parser.add_argument("--imgsz", type=int, default=640)
    args = parser.parse_args()

    try:
        train_data_yaml = build_autosplit_data_yaml(args.data)

        print("--- 训练配置确认 ---")
        print(f"数据集: {train_data_yaml}")
        print(f"训练轮数: {args.epochs}")
        print(f"批次大小: {args.batch}")
        sys.stdout.flush()

        # 使用最小的 yolov8n 模型作为底座
        from ultralytics import YOLO

        model = YOLO("yolov8n.pt")

        # 开始训练
        model.train(
            data=train_data_yaml,
            epochs=args.epochs,
            batch=args.batch,
            imgsz=args.imgsz,
            project="runs",
            name="cow_detect",
            verbose=False,
        )
        generate_loss_curve(model.trainer)
        save_train_to_database(args, train_data_yaml, model.trainer)
        print("--- 训练正常结束 ---")

    except Exception as e:
        try:
            save_train_record(
                {
                    "data_yaml": str(args.data),
                    "epochs": args.epochs,
                    "batch_size": args.batch,
                    "imgsz": args.imgsz,
                    "status": "failed",
                }
            )
        except Exception:
            pass
        print(f"Python Error: {str(e)}")
        sys.stdout.flush()
        sys.exit(1)

    finally:
        sys.stdout.flush()


if __name__ == "__main__":
    main()
