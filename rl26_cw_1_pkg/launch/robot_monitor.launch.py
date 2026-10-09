from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():

    publish_frequency = LaunchConfiguration('publish_frequency')
    print_received = LaunchConfiguration('print_received')

    return LaunchDescription([

        DeclareLaunchArgument(
            'publish_frequency',
            default_value='1.0',
            description='Publisher frequency in Hz'
        ),

        DeclareLaunchArgument(
            'print_received',
            default_value='true',
            description='Enable subscriber logging'
        ),

        Node(
            package='rl26_cw_1_pkg',
            executable='robot_state_publisher',
            name='robot_state_publisher',
            output='screen',
            parameters=[{
                'publish_frequency': publish_frequency
            }]
        ),

        Node(
            package='rl26_cw_1_pkg',
            executable='robot_state_subscriber',
            name='robot_state_subscriber',
            output='screen',
            parameters=[{
                'print_received': print_received
            }]
        )
    ])
