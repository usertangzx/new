import argparse
import os
import sys

# 强制量化/导出日志按 UTF-8 输出，配合 Qt 里的 QString::fromUtf8 解决中文乱码
os.environ["PYTHONUTF8"] = "1"
os.environ["PYTHONIOENCODING"] = "utf-8"
os.environ["YOLO_AUTOINSTALL"] = "False"

if hasattr(sys.stdout, "reconfigure"):
    sys.stdout.reconfigure(encoding="utf-8")
if hasattr(sys.stderr, "reconfigure"):
    sys.stderr.reconfigure(encoding="utf-8")

from ultralytics import YOLO

if __name__ == '__main__':
    # 1. 设置极简的参数接收器
    parser = argparse.ArgumentParser()
    parser.add_argument('--weights', type=str, required=True, help='模型权重路径 (.pt)')
    parser.add_argument('--format', type=str, default='onnx', help='导出格式 (onnx 或 engine)')
    args = parser.parse_args()

    # 2. 打印日志，方便 Qt 界面捕获
    print(f"[*] 正在加载训练好的模型权重: {args.weights}")
    print(f"[*] 准备启动量化引擎，目标格式: {args.format.upper()}")

    # 3. 加载模型
    model = YOLO(args.weights)

    # 4. 执行核心导出命令
    if args.format == 'engine':
        model.export(format=args.format, half=True, device=0)
    else:
        model.export(format=args.format)

    print("[*] 导出指令已发送，等待 Ultralytics 引擎处理完毕...")
