from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from ament_index_python.packages import get_package_share_directory
import os


def generate_launch_description():
    pkg_share = get_package_share_directory('vision')
    config_file = os.path.join(pkg_share, 'config', 'camera_params.yaml')
    
    width_arg = DeclareLaunchArgument(
        'width',
        default_value='640',
        description='Image width'
    )
    
    height_arg = DeclareLaunchArgument(
        'height',
        default_value='480',
        description='Image height'
    )
    
    fps_arg = DeclareLaunchArgument(
        'fps',
        default_value='30',
        description='Frame rate'
    )
    
    frame_id_arg = DeclareLaunchArgument(
        'frame_id',
        default_value='camera_link',
        description='Frame ID for camera'
    )
    
    node = Node(
        package='vision',
        executable='streamer_node',
        name='streamer',
        output='screen',
        parameters=[
            config_file,
            {
                'width': LaunchConfiguration('width'),
                'height': LaunchConfiguration('height'),
                'fps': LaunchConfiguration('fps'),
                'frame_id': LaunchConfiguration('frame_id'),
            }
        ],
        remappings=[
            ('/camera/color/image_raw', '/vision/color/image_raw'),
            ('/camera/depth/image_raw', '/vision/depth/image_raw'),
            ('/camera/camera_info', '/vision/camera_info'),
        ]
    )
    
    return LaunchDescription([
        width_arg,
        height_arg,
        fps_arg,
        frame_id_arg,
        node
    ])

