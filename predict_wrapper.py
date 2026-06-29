import argparse
import sys
import io
import os
from ultralytics import YOLO

from db_utils import save_inference_record

# 强制输出 UTF-8，防止乱码
os.environ["PYTHONUTF8"] = "1"
os.environ["PYTHONIOENCODING"] = "utf-8"
sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding='utf-8')
sys.stderr = io.TextIOWrapper(sys.stderr.buffer, encoding='utf-8')

# 关闭花里胡哨的进度条
os.environ["TQDM_DISABLE"] = "1"

if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument('--weights', type=str, required=True)
    parser.add_argument('--source', type=str, required=True)
    args = parser.parse_args()

    print(f"[*] 正在加载 YOLO 引擎: {args.weights}")
    model_path = args.weights

    try:
        # 加载刚才导出的 ONNX 模型
        # 如果传入的是 .xml 文件，自动提取它所在的文件夹路径
        if model_path.endswith('.xml'):
            model_path = os.path.dirname(model_path)
            print(f"[*] 侦测到 OpenVINO 格式，已自动重定向至文件夹: {model_path}")

        # ================= 修改加载逻辑 =================
        # 把原来的 model = YOLO(args.weights) 改成下面这行
        model = YOLO(model_path, task='detect')
        print(f"[*] 正在批量扫描: {args.source}")

        # 核心：执行批量推理，save=True 代表自动保存画好框的图片！
        results = model.predict(
            source=args.source,
            save=True,
            project="runs",
            name="inference",
            conf=0.03,
            imgsz=640,
            exist_ok=True,
            verbose=False  # 禁用默认的啰嗦日志
        )

        cow_total = 0
        empty_imgs = 0
        result_dir = ""

        # 遍历每一张图的结果，生成我们自己的日志
        for res in results:
            img_name = os.path.basename(res.path)
            count = len(res.boxes)  # 这张图里框了几个目标
            result_dir = str(res.save_dir)

            if count > 0:
                cow_total += count
                print(f"  [分析完成] {img_name} -> 发现目标: {count} 头")
            else:
                empty_imgs += 1
                print(f"  [分析完成] {img_name} -> 未检测到目标")

        print("\n========================================")
        print("YOLOv8 批量推理体检报告 ")
        print("========================================")
        print(f"处理总图数: {len(results)} 张")
        print(f"累计检出牛只: {cow_total} 头")
        if len(results) > 0:
            print(f"带框结果图已保存至: {results[0].save_dir}")
            result_dir = str(results[0].save_dir)
        print("========================================")

        try:
            save_inference_record(
                {
                    "model_path": model_path,
                    "source_dir": args.source,
                    "result_dir": result_dir,
                    "image_count": len(results),
                    "detected_count": cow_total,
                    "empty_count": empty_imgs,
                    "status": "success",
                }
            )
            print("[*] 推理记录已保存到 MySQL 数据库。")
        except Exception as db_error:
            print(f"[!] 推理记录保存数据库失败：{db_error}")

    except Exception as e:
        try:
            save_inference_record(
                {
                    "model_path": model_path,
                    "source_dir": args.source,
                    "status": "failed",
                }
            )
        except Exception:
            pass
        print(f"\n❌ 推理过程中发生错误: {str(e)}")
        sys.exit(1)
