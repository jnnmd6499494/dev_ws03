# ============================================================
# CMakeLists.txt — C++ 包的构建文件
# 自定义消息接口（.msg）必须用 CMake 构建，不能是纯 Python 包
# ============================================================

# -------------------- 1. CMake 最低版本 + 项目名 --------------------
cmake_minimum_required(VERSION 3.8)
project(base_interfaces_demo)   # 项目名 = 包名

# -------------------- 2. 编译选项（可选的警告开关）-------------------
if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# ==================== 3. find_package: 找依赖 ====================
# 语法: find_package(<包名> REQUIRED)
# REQUIRED 表示"找不到就报错，不继续"

find_package(ament_cmake REQUIRED)
# ↑ 每个 CMake 包必须有的，提供 ament 构建宏

find_package(rosidl_default_generators REQUIRED)
# ↑ 消息代码生成器：
#   能把 Student.msg 编译成 C++ 的 .hpp、Python 的 .py 等

# -------------------- 4. 消息接口生成（核心！）-------------------
# rosidl_generate_interfaces() 做了几件事：
#   1. 读取 msg/Student.msg
#   2. 生成 C++ 头文件（可以给 cpp01_topic 用）
#   3. 生成 Python 模块（可以给 py01_topic 用，import base_interfaces_demo.msg）
#
# 以后新增消息，在括号里加一行就行，比如：
#   "msg/Student.msg"
#   "msg/Teacher.msg"
#   "srv/GetScore.srv"
rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/Student.msg"
  "srv/AddInts.srv"
  "action/Progress.action"
)

# -------------------- 5. 测试配置（可忽略）--------------------
if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  set(ament_cmake_copyright_FOUND TRUE)   # 跳过版权检查
  set(ament_cmake_cpplint_FOUND TRUE)     # 跳过 cpplint
  ament_lint_auto_find_test_dependencies()
endif()

# -------------------- 6. 生成包 --------------------
# 固定写法，每个 CMake 包最后都要调用
ament_package()
