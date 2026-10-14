from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():

    # Declare launch arguments
    publish_frequency_arg = DeclareLaunchArgument(
        'publish_frequency',
        default_value='1.0',
        description='Publisher frequency in Hz'
    )

    print_received_arg = DeclareLaunchArgument(
        'print_received',
        default_value='true',
        description='Enable subscriber logging'
    )

    # Retrieve launch configurations
    publish_frequency = LaunchConfiguration('publish_frequency')
    print_received = LaunchConfiguration('print_received')

    # Publisher node
    robot_state_publisher_node = Node(
        package="rl26_cw_1_pkg",
        executable="robot_state_publisher",
        output="screen",
        parameters=[{"publish_frequency": publish_frequency}],
    )

    # Subscriber node
    robot_state_subscriber_node = Node(
        package="rl26_cw_1_pkg",
        executable="robot_state_subscriber",
        output="screen",
        parameters=[{"print_received": print_received}],
    )

    return LaunchDescription([
        publish_frequency_arg,
        print_received_arg,
        robot_state_publisher_node,
        robot_state_subscriber_node,
    ])