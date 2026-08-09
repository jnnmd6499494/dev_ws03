# ============================================================
# setup.py — Python 包的构建配置文件
# colcon build 读这个文件，把代码安装到 install/ 目录
# ============================================================

from setuptools import find_packages, setup

# 包名，必须和 package.xml 里的 <name> 一致
package_name = 'py01_topic'

setup(
    # -------------------- 1. 包的基本信息 --------------------
    name=package_name,          # 包名
    version='0.0.0',            # 版本号，随便写，不影响功能
    maintainer='phh',           # 作者
    maintainer_email='phh@todo.todo',
    description='TODO: Package description',
    license='TODO: License declaration',

    # -------------------- 2. 哪些 Python 文件要安装 --------------------
    # find_packages() 自动找到所有包含 __init__.py 的目录
    # exclude=['test'] 排除测试目录，不安装
    packages=find_packages(exclude=['test']),

    # -------------------- 3. 数据文件（非 Python 文件）------------------
    data_files=[
        # 第一项：告诉 ROS 2 "这个包存在" 的标记文件
        # 固定写法，每个 Python 包都要有
        ('share/ament_index/resource_index/packages',
            ['resource/' + package_name]),

        # 第二项：把 package.xml 拷贝到安装目录
        # 固定写法，让 ROS 2 工具能找到包的元信息
        ('share/' + package_name, ['package.xml']),
    ],

    # -------------------- 4. 依赖和安装选项 --------------------
    install_requires=['setuptools'],  # 安装时需要的 Python 包
    zip_safe=True,                    # 允许以 zip 形式安装（默认 True）

    # -------------------- 5. 测试依赖（可选）--------------------
    extras_require={
        'test': ['pytest'],
    },

    # ==================== 6. 重点：可执行文件入口 ====================
    # 这里定义 ros2 run 能调用的命令
    # 格式：'命令名 = 包名.文件名:函数名'
    #        ↑ ros2 run 用的名字    ↑ 文件路径(用.分隔) + : + main函数名
    #
    # 例：ros2 run py01_topic demo01_talker_str_py
    #     → 执行 py01_topic/demo01_talker_str_py.py 里的 main()
    entry_points={
        'console_scripts': [
            'demo01_talker_str_py = py01_topic.demo01_talker_str_py:main',
            'demo02_listener_str_py = py01_topic.demo02_listener_str_py:main',
            'demo03_talker_stu_py = py01_topic.demo03_talker_stu_py:main',
            'demo04_listener_stu_py = py01_topic.demo04_listener_stu_py:main',
        ],
    },
)
