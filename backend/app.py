"""
HealthTrack Backend API
智能医药物流监测系统 - 后端服务
提供实时数据和AI预测接口
"""

from flask import Flask, jsonify
from flask_cors import CORS
import threading
import time
import math
import random
from datetime import datetime
from collections import deque

app = Flask(__name__)
CORS(app)

# 内存存储最近100条数据
data_buffer = deque(maxlen=100)
current_time = 0

def generate_sensor_data():
    """生成模拟传感器数据"""
    global current_time
    current_time += 1

    # 温度：基准25°C + 正弦波动 + 随机噪声
    temp = 25 + 3 * math.sin(current_time * 0.1) + random.uniform(-0.5, 0.5)

    # 湿度：基准60% + 余弦波动 + 随机噪声
    humidity = 60 + 10 * math.cos(current_time * 0.08) + random.uniform(-2, 2)

    # 光照：200-800范围随机
    light = random.randint(200, 800)

    # GPS：重庆市坐标附近随机
    gps_lat = 29.5647 + random.uniform(-0.01, 0.01)
    gps_lng = 106.5507 + random.uniform(-0.01, 0.01)

    return {
        'timestamp': int(time.time()),
        'temperature': round(temp, 2),
        'humidity': round(humidity, 2),
        'light': light,
        'gps': {'lat': round(gps_lat, 6), 'lng': round(gps_lng, 6)},
        'alert': 'HIGH_TEMPERATURE' if temp > 30 else None
    }

def data_generator():
    """后台线程：每5秒生成新数据"""
    while True:
        data = generate_sensor_data()
        data_buffer.append(data)
        time.sleep(5)

@app.route('/api/data', methods=['GET'])
def get_data():
    """获取最新50条数据"""
    return jsonify({
        'success': True,
        'data': list(data_buffer)[-50:],
        'device_id': 'ESP32_001'
    })

@app.route('/api/predict', methods=['GET'])
def predict():
    """AI预测接口：预测未来12个数据点（1小时）"""
    if len(data_buffer) < 10:
        return jsonify({'success': False, 'message': 'Not enough data'})

    recent = list(data_buffer)[-20:]
    temps = [d['temperature'] for d in recent]

    # 简单趋势预测
    trend = (temps[-1] - temps[0]) / len(temps)
    predictions = []

    for i in range(1, 13):
        pred_temp = temps[-1] + trend * i + random.uniform(-0.3, 0.3) * math.exp(-i/10)
        predictions.append({
            'timestamp': int(time.time()) + i * 300,
            'temperature': round(pred_temp, 2)
        })

    return jsonify({
        'success': True,
        'predictions': predictions
    })

if __name__ == '__main__':
    # 启动后台数据生成线程
    thread = threading.Thread(target=data_generator, daemon=True)
    thread.start()

    print("HealthTrack Backend Server Starting...")
    print("API: http://localhost:5000")
    app.run(host='0.0.0.0', port=5000, debug=True)
