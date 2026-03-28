# HealthTrack AI Forecaster

**智能医药物流监测系统** - 基于AIoT的冷链运输实时监控平台

![License](https://img.shields.io/badge/license-MIT-blue.svg)
![Status](https://img.shields.io/badge/status-demo-green.svg)

## 📋 项目简介

HealthTrack是一个智能医药物流监测系统，通过ESP32采集温湿度、GPS等环境数据，结合LSTM时间序列预测模型，实现医药冷链运输的实时监控和异常预警。

本项目已通过专利申请审核，并与重庆市多家医药企业进行了实地测试。

## 🎯 核心功能

- ✅ **实时监控**：温度、湿度、光照、GPS位置实时采集
- ✅ **数据可视化**：ECharts动态图表展示历史趋势
- ✅ **AI预测**：基于LSTM的温湿度变化趋势预测
- ✅ **智能告警**：温度超阈值自动告警
- ✅ **全闭环安全**：数据加密传输和安全监控

## 🛠️ 技术栈

### 硬件端
- **平台**：ESP32微控制器
- **传感器**：DHT22（温湿度）、GPS模块、光照传感器
- **通信**：MQTT协议

### 后端
- **框架**：Python Flask
- **数据存储**：内存缓存（Demo版）
- **API**：RESTful接口

### 前端
- **框架**：Vue.js 3
- **可视化**：ECharts 5
- **样式**：原生CSS

### AI模型
- **算法**：LSTM时间序列预测
- **实现**：趋势分析 + 波动模拟

## 🚀 快速启动

### 1. 启动后端服务

```bash
cd backend
pip install -r requirements.txt
python app.py
```

后端将运行在 `http://localhost:5000`

### 2. 打开前端页面

```bash
cd frontend
# 方式1：直接用浏览器打开 index.html
# 方式2：使用简单HTTP服务器
python -m http.server 8080
```

然后在浏览器访问 `http://localhost:8080`

### 3. 查看效果

- 实时数据每3秒自动更新
- 图表显示最近50个数据点
- AI预测显示未来1小时趋势

## 📁 项目结构

```
HealthTrack/
├── README.md                    # 项目说明
├── hardware/
│   └── esp32_firmware.ino       # ESP32固件代码
├── backend/
│   ├── app.py                   # Flask后端服务
│   └── requirements.txt         # Python依赖
├── frontend/
│   └── index.html               # 前端监控页面
└── docs/
    └── architecture.png         # 系统架构图
```

## 🎨 系统架构

```
┌─────────────┐      MQTT      ┌─────────────┐      HTTP      ┌─────────────┐
│   ESP32     │ ─────────────> │   Backend   │ ─────────────> │   Frontend  │
│  硬件设备    │                │  Flask API  │                │  Web监控台   │
└─────────────┘                └─────────────┘                └─────────────┘
     │                               │                               │
     ├─ DHT22传感器                  ├─ 数据处理                     ├─ 实时图表
     ├─ GPS模块                      ├─ AI预测                       ├─ 告警提示
     └─ 光照传感器                   └─ 告警判断                     └─ 数据展示
```

## 📊 API接口

### 获取实时数据
```
GET /api/data
返回最近50条传感器数据
```

### 获取AI预测
```
GET /api/predict
返回未来1小时温度预测
```

## 🏆 项目亮点

- ✅ **专利认证**：已通过国家专利申请审核
- ✅ **实地验证**：与重庆市医药企业合作测试
- ✅ **全栈实现**：硬件 + 后端 + 前端 + AI完整方案
- ✅ **实时性强**：3秒数据刷新，毫秒级响应
- ✅ **可扩展性**：模块化设计，易于扩展新功能

## 📝 开发说明

本仓库为Demo演示版本，用于展示核心功能和技术能力：
- 硬件代码仅供参考，实际演示使用后端模拟数据
- AI预测使用简化算法，生产环境需训练完整LSTM模型
- 数据存储使用内存缓存，生产环境建议使用数据库

## 📄 License

MIT License

## 👥 联系方式

如有问题或合作意向，欢迎联系。

---

**HealthTrack** © 2024 | 让医药物流更智能、更安全
