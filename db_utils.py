import os

import pymysql


DB_HOST = os.getenv("COW_DB_HOST", "localhost")
DB_PORT = int(os.getenv("COW_DB_PORT", "3306"))
DB_USER = os.getenv("COW_DB_USER", "root")
DB_PASSWORD = os.getenv("COW_DB_PASSWORD", "200235")
DB_NAME = os.getenv("COW_DB_NAME", "cow_detect")


def _connect(database=None):
    return pymysql.connect(
        host=DB_HOST,
        port=DB_PORT,
        user=DB_USER,
        password=DB_PASSWORD,
        database=database,
        charset="utf8mb4",
        autocommit=True,
    )


def _ensure_column(cursor, table_name, column_name, column_definition):
    cursor.execute(f"SHOW COLUMNS FROM `{table_name}` LIKE %s", (column_name,))
    if cursor.fetchone() is None:
        cursor.execute(f"ALTER TABLE `{table_name}` ADD COLUMN {column_name} {column_definition}")


def init_database():
    # 数据库和表不存在时自动创建；已经存在则不会覆盖原数据。
    with _connect() as conn:
        with conn.cursor() as cursor:
            cursor.execute(
                f"CREATE DATABASE IF NOT EXISTS `{DB_NAME}` "
                "DEFAULT CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci"
            )

    with _connect(DB_NAME) as conn:
        with conn.cursor() as cursor:
            cursor.execute(
                """
                CREATE TABLE IF NOT EXISTS train_records (
                    id INT AUTO_INCREMENT PRIMARY KEY,
                    train_time DATETIME DEFAULT CURRENT_TIMESTAMP,
                    data_yaml VARCHAR(500),
                    epochs INT,
                    batch_size INT,
                    imgsz INT,
                    train_images INT,
                    val_images INT,
                    precision_value FLOAT,
                    recall_value FLOAT,
                    map50 FLOAT,
                    map50_95 FLOAT,
                    result_dir VARCHAR(500),
                    best_pt_path VARCHAR(500),
                    status VARCHAR(50)
                ) DEFAULT CHARSET=utf8mb4
                """
            )
            cursor.execute(
                """
                CREATE TABLE IF NOT EXISTS inference_records (
                    id INT AUTO_INCREMENT PRIMARY KEY,
                    infer_time DATETIME DEFAULT CURRENT_TIMESTAMP,
                    model_path VARCHAR(500),
                    source_dir VARCHAR(500),
                    result_dir VARCHAR(500),
                    image_count INT,
                    detected_count INT,
                    empty_count INT,
                    status VARCHAR(50)
                ) DEFAULT CHARSET=utf8mb4
                """
            )
            _ensure_column(cursor, "inference_records", "detected_count", "INT")
            _ensure_column(cursor, "inference_records", "empty_count", "INT")
            _ensure_column(cursor, "train_records", "train_images", "INT")
            _ensure_column(cursor, "train_records", "val_images", "INT")
            _ensure_column(cursor, "train_records", "precision_value", "FLOAT")
            _ensure_column(cursor, "train_records", "recall_value", "FLOAT")
            _ensure_column(cursor, "train_records", "map50", "FLOAT")
            _ensure_column(cursor, "train_records", "map50_95", "FLOAT")
            _ensure_column(cursor, "train_records", "result_dir", "VARCHAR(500)")
            _ensure_column(cursor, "train_records", "best_pt_path", "VARCHAR(500)")


def save_train_record(record):
    init_database()
    sql = """
        INSERT INTO train_records
        (data_yaml, epochs, batch_size, imgsz, train_images, val_images,
         precision_value, recall_value, map50, map50_95,
         result_dir, best_pt_path, status)
        VALUES
        (%s, %s, %s, %s, %s, %s, %s, %s, %s, %s, %s, %s, %s)
    """
    values = (
        record.get("data_yaml"),
        record.get("epochs"),
        record.get("batch_size"),
        record.get("imgsz"),
        record.get("train_images"),
        record.get("val_images"),
        record.get("precision_value"),
        record.get("recall_value"),
        record.get("map50"),
        record.get("map50_95"),
        record.get("result_dir"),
        record.get("best_pt_path"),
        record.get("status"),
    )
    with _connect(DB_NAME) as conn:
        with conn.cursor() as cursor:
            cursor.execute(sql, values)


def save_inference_record(record):
    init_database()
    sql = """
        INSERT INTO inference_records
        (model_path, source_dir, result_dir, image_count, detected_count, empty_count, status)
        VALUES
        (%s, %s, %s, %s, %s, %s, %s)
    """
    values = (
        record.get("model_path"),
        record.get("source_dir"),
        record.get("result_dir"),
        record.get("image_count"),
        record.get("detected_count"),
        record.get("empty_count"),
        record.get("status"),
    )
    with _connect(DB_NAME) as conn:
        with conn.cursor() as cursor:
            cursor.execute(sql, values)
