# QML Client Application

这是一个使用QML作为前端，C++作为后端逻辑的客户端应用程序，具备登录、注册、密码找回、商品展示、发布商品、支付和即时聊天功能。

## 项目结构

```
/workspace/
├── CMakeLists.txt          # CMake构建配置文件
├── src/                    # C++源代码
│   ├── main.cpp            # 应用程序入口
│   ├── network/            # 网络层
│   │   ├── HttpManager.h   # HTTP管理器头文件
│   │   ├── HttpManager.cpp # HTTP管理器实现
│   │   ├── WebSocketManager.h   # WebSocket管理器头文件
│   │   └── WebSocketManager.cpp # WebSocket管理器实现
│   ├── business/           # 业务逻辑层
│   │   ├── AuthService.h   # 认证服务头文件
│   │   ├── AuthService.cpp # 认证服务实现
│   │   ├── ProductService.h   # 商品服务头文件
│   │   ├── ProductService.cpp # 商品服务实现
│   │   ├── PaymentService.h   # 支付服务头文件
│   │   ├── PaymentService.cpp # 支付服务实现
│   │   ├── ChatService.h      # 聊天服务头文件
│   │   └── ChatService.cpp    # 聊天服务实现
│   └── models/             # 数据模型层
│       ├── UserModel.h     # 用户模型头文件
│       ├── UserModel.cpp   # 用户模型实现
│       ├── ProductModel.h  # 商品模型头文件
│       ├── ProductModel.cpp # 商品模型实现
│       ├── ChatModel.h     # 聊天模型头文件
│       └── ChatModel.cpp   # 聊天模型实现
└── qml/                    # QML界面文件
    ├── Main.qml            # 主界面
    ├── Login.qml           # 登录界面
    ├── Register.qml        # 注册界面
    ├── ForgotPassword.qml  # 密码找回界面
    ├── Home.qml            # 首页
    ├── ProductList.qml     # 商品列表界面
    ├── PublishProduct.qml  # 发布商品界面
    ├── Chat.qml            # 聊天界面
    └── Payment.qml         # 支付界面
```

## 架构设计

### 分层架构
1. **网络层** (`src/network/`): 处理HTTP和WebSocket连接
2. **业务逻辑层** (`src/business/`): 实现业务逻辑
3. **数据模型层** (`src/models/`): 管理应用数据
4. **界面层** (`qml/`): QML用户界面

### 设计原则
- 高内聚，低耦合
- 网络层与业务逻辑层分离
- 业务逻辑层与界面层分离
- 使用信号和槽机制进行组件间通信

## 功能说明

1. **登录/注册**: 通过HTTP API进行用户认证
2. **密码找回**: 通过邮件重置密码功能
3. **商品展示**: 获取并展示商品列表
4. **发布商品**: 创建新商品
5. **支付**: 处理支付流程
6. **即时聊天**: 通过WebSocket实现实时聊天

## 构建说明

1. 确保安装了Qt6开发环境
2. 在项目根目录执行以下命令:

```bash
mkdir build
cd build
cmake ..
make
```

3. 运行生成的可执行文件

## API接口

- 认证: `http://localhost:8080/api/auth/`
- 商品: `http://localhost:8080/api/products/`
- 支付: `http://localhost:8080/api/payments/`
- 聊天: `ws://localhost:8080/ws/chat`

## 注意事项

- 此项目为示例项目，实际使用时需要连接真实的后端API
- WebSocket连接需要后端支持
- 所有API地址在代码中硬编码，可根据需要修改
