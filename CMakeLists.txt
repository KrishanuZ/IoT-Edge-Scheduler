cmake_minimum_required(VERSION 3.10)
project(OS_Simulator C)

# For testing:
add_executable(run.exe archive/test-scheduler.c src/task.c src/list.c src/scheduler.c)

# For actual execution
# add_executable(run.exe src/main.c src/scheduler.c src/list.c src/task.c)

target_include_directories(run.exe PRIVATE include)