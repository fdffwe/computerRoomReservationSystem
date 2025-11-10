-- 初始化数据库（确保每次执行得到干净结构）
-- DROP DATABASE IF EXISTS test;
CREATE DATABASE test;
USE test;

-- 用户信息表：主键自增，role 使用 int 表示 0 学生 1 老师 2 管理员
CREATE TABLE user_info (
    user_id INT AUTO_INCREMENT PRIMARY KEY,
    account VARCHAR(30) UNIQUE NOT NULL,
    pwd VARCHAR(30) NOT NULL,
    role INT NOT NULL
);

-- 机房信息表：主键自增
CREATE TABLE room_info (
    room_id INT AUTO_INCREMENT PRIMARY KEY,
    capacity INT
);

-- 预约订单表：主键自增 + 外键引用
CREATE TABLE order_info (
    order_id INT AUTO_INCREMENT PRIMARY KEY,
    user_id INT,
    room_id INT,
    order_date date,
    time_slot int,
    status INT,
    FOREIGN KEY (user_id) REFERENCES user_info(user_id),
    FOREIGN KEY (room_id) REFERENCES room_info(room_id)
);

-- 示例初始管理员账号（不指定 user_id，自增生成）
INSERT INTO user_info (account, pwd, role) VALUES ("admin", "123", 2);

