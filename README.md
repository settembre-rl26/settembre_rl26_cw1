# Robotics Lab - Classwork 1

## Overview

This repository contains the first Hands-on Class assignment for the Robotics Lab course.

The objective is to develop a ROS 2 application consisting of two C++ nodes communicating through a topic, using a custom message interface.

The project also demonstrates the use of ROS 2 parameters and launch files to configure and execute multiple nodes.

## Project Structure

The project contains two ROS 2 packages:

- `rl26_cw_1_pkg`: contains the publisher, subscriber, and launch file.
- `rl26_cw_1_interfaces`: contains the custom message definition.

The directory structure is:

```text
settembre_rl26_classwork_1/
├── rl26_cw_1_interfaces/
│   └── msg/
│       └── RobotState.msg
│
├── rl26_cw_1_pkg/
│   ├── src/
│   │   ├── robot_state_publisher.cpp
│   │   └── robot_state_subscriber.cpp
│   └── launch/
│       └── robot_monitor.launch.py
│
└── README.md
```

## Custom ROS 2 Interface

The custom message `RobotState.msg` is defined as:

```text
float64 x
float64 y
float64 velocity
string status
```

The message represents the state of a simulated mobile robot.

The fields contain the robot position, linear velocity, and operational status.

## Publisher and Subscriber

The application consists of two C++ nodes.

### Publisher

The `robot_state_publisher` node periodically publishes simulated robot state data on the `/robot_state` topic.

The publishing frequency can be configured through a ROS 2 parameter.

### Subscriber

The `robot_state_subscriber` node subscribes to the `/robot_state` topic and receives messages of type `RobotState`.

The received information can be displayed in the terminal.

## ROS 2 Parameters

Two parameters are implemented:

| Node | Parameter | Default | Description |
|------|-----------|---------|-------------|
| Publisher | `publish_frequency` | 1.0 | Publishing frequency in Hz |
| Subscriber | `print_received` | true | Enable or disable received message logging |

The parameters can be configured using ROS 2 command-line arguments.

For example:

```bash
ros2 run rl26_cw_1_pkg robot_state_publisher --ros-args -p publish_frequency:=5.0
```

```bash
ros2 run rl26_cw_1_pkg robot_state_subscriber --ros-args -p print_received:=true
```

## Build

The application was developed using ROS 2 Humble.

Place both packages inside the `src` directory of a ROS 2 workspace.

From the workspace root, build the packages:

```bash
colcon build --packages-up-to rl26_cw_1_pkg
```

Source the workspace:

```bash
source install/setup.bash
```

## Launch File

A Python launch file was implemented to start both nodes simultaneously.

To launch the application with default parameters:

```bash
ros2 launch rl26_cw_1_pkg robot_monitor.launch.py
```

To specify custom parameters:

```bash
ros2 launch rl26_cw_1_pkg robot_monitor.launch.py publish_frequency:=5.0 print_received:=true
```

The publisher will publish messages at 5 Hz, while the subscriber will display the received data.

To disable subscriber logging:

```bash
ros2 launch rl26_cw_1_pkg robot_monitor.launch.py publish_frequency:=5.0 print_received:=false
```

## Verification

The communication between the publisher and subscriber can be verified using:

```bash
ros2 topic info /robot_state
```

Expected output:

```text
Type: rl26_cw_1_interfaces/msg/RobotState
Publisher count: 1
Subscription count: 1
```

The publishing frequency can be measured using:

```bash
ros2 topic hz /robot_state
```

## Conclusion

The application demonstrates the main concepts of ROS 2 communication, including publisher/subscriber nodes, custom message interfaces, parameters, and launch files.

All the required functionalities were successfully implemented and tested.
