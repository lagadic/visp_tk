AprilTag tutorial
=================

This is a tutorial for the ``visp_apriltag`` package. The documentation of the AprilTag and ArUco tags detector provided
by ViSP can be found `here <https://visp-doc.inria.fr/doxygen/visp-daily/classvpDetectorAprilTag.html>`__.
ViSP documentation also provides step-by-step tutorials to progressively learn how to use the detector
`here <https://visp-doc.inria.fr/doxygen/visp-daily/tutorial-detection-apriltag.htmll>`__ .

Consequently, this tutorial will not focus on explaining the meaning of the different parameters of the
detector, but instead focus on the specificities on how to use the ``visp_apriltag`` package.

We provide two examples on how to use the ``visp_apriltag`` package: one that works with a live camera thanks to
the ``v4l2_camera`` package, and one that uses a pre-recorded rosbag. We will first have a look to the tutorial
that uses a live camera.

Tutorial using a live camera
----------------------------

Purpose of this tutorial
++++++++++++++++++++++++

The purpose of this tutorial is to have a simple situation where we assume that all the tags have the same dimension.

How to launch it
++++++++++++++++
If you compiled the packages, you have to source the workspace in which you have compiled the packages.
Otherwise, if you installed the packages using the package manager, you only have to source the ``/opt/ros/${ROS_DISTRO}/setup.bash``
file (or one of the other ``setup`` files if you are not using bash).

Then you can run:

.. code-block:: shell

  ros2 launch visp_tk_tutorials apriltag_tracker_live_v4l_launch.py

If you get the following error when launching the launch file, it is because your camera has not been calibrated yet.
See for instance the documentation of the `camera_calibration package <https://docs.ros.org/en/rolling/p/camera_calibration/doc/tutorial_mono.html>`__
to see how to calibrate your camera.

.. code-block:: shell

  [camera.v4l2_camera]: using default calibration URL
  [v4l2_camera_node-1] [INFO]  [camera.v4l2_camera]: camera calibration URL: file:///home/${USER}/.ros/camera_info/integrated_webcam_hd:_integrate.yaml
  [v4l2_camera_node-1] [ERROR] [camera_calibration_parsers]: Unable to open camera calibration file [/home/${USER}/.ros/camera_info/integrated_webcam_hd:_integrate.yaml]
  [v4l2_camera_node-1] [WARN]  [camera.v4l2_camera]: Camera calibration file /home/${USER}/.ros/camera_info/integrated_webcam_hd:_integrate.yaml not found
  [visp_apriltag_node-2] [INFO] [tracker_apriltag]: Receive image
  [visp_apriltag_node-2] [INFO] [tracker_apriltag]: Waiting for camera info...
  [visp_apriltag_node-2] terminate called after throwing an instance of 'std::runtime_error'
  [visp_apriltag_node-2]   what():  uncalibrated camera

The launch file accepts different arguments. To have the list and the explanations related to the
arguments, please run:

.. code-block:: shell

  ros2 launch visp_tk_tutorials apriltag_tracker_live_v4l_launch.py --show-args

When you start the launch file, the detector will be turned on, and you should see the result of
the detection on screen. It should look like the following image (please be careful of using the same tag
family than the one set as the launch argument ``tag_family``):

.. figure:: images/apriltag_live_detect.png
   :width: 90%
   :align: center

Code explanation
++++++++++++++++

Let's have a look at ``apriltag_tracker_live_v4l_launch.py``:

.. literalinclude:: /_code/launch/apriltag_tracker_live_v4l_launch.py
  :language: python
  :linenos:

We will break it down to better understand it.

First, we begin by declaring the parameters that will be needed by the ``v4l2_camera`` node. See the
`v4l2_camera documentation <https://gitlab.com/boldhearts/ros2_v4l2_camera/#nodes>`__ for
more details on these parameters.

.. literalinclude:: /_code/launch/apriltag_tracker_live_v4l_launch.py
  :language: python
  :lineno-match:
  :start-after: BEGIN_V4L2_ARGUMENTS
  :end-before: END_V4L2_ARGUMENTS

Then, we declare the parameters of the ``visp_apriltag`` node. See
`visp_apriltag documentation <../visp_apriltag/index.html#node-parameters>`__
for a detailed explanation of its parameters.

.. literalinclude:: /_code/launch/apriltag_tracker_live_v4l_launch.py
  :language: python
  :lineno-match:
  :start-after: BEGIN_APRILTAG_ARGUMENTS
  :end-before: END_APRILTAG_ARGUMENTS

The important thing to notice is that the behavior of the ``visp_apriltag`` node if the launch file is launched
without any arguments is to consider that all the tags have a size of ``0.1`` meter and that the node will not publish
any messages on the ``pose`` topic.

Then, we create the ``v4l2_camera`` node as a component, using some launch arguments and some hard-coded values
for its parameters. ``use_intra_process_comms`` permits to pass the images to the tracker without going through DDS:

.. literalinclude:: /_code/launch/apriltag_tracker_live_v4l_launch.py
  :language: python
  :lineno-match:
  :start-after: BEGIN_V4L2_NODE
  :end-before: END_V4L2_NODE

Then, we create the ``visp_apriltag`` node as a component, using some launch arguments and some hard-coded values
for its parameters:

.. literalinclude:: /_code/launch/apriltag_tracker_live_v4l_launch.py
  :language: python
  :lineno-match:
  :start-after: BEGIN_APRILTAG_NODE
  :end-before: END_APRILTAG_NODE

Both components are loaded in the same component container, i.e. in the same process. The container must be
single-threaded since the ViSP displays used by the tracker must always be used from the thread that created them:

.. literalinclude:: /_code/launch/apriltag_tracker_live_v4l_launch.py
  :language: python
  :lineno-match:
  :start-after: BEGIN_CONTAINER
  :end-before: END_CONTAINER

Finally, we ask to stop all the nodes once the container is closed, which happens when the ``visp_apriltag``
tracker is killed by a right click on the window.

.. literalinclude:: /_code/launch/apriltag_tracker_live_v4l_launch.py
  :language: python
  :lineno-match:
  :start-after: BEGIN_SHUTDOWN
  :end-before: END_SHUTDOWN

Tutorial using a rosbag
-----------------------

Purpose of this tutorial
++++++++++++++++++++++++

The purpose of this tutorial is to learn how to handle situations where the tags may have different sizes.

How to launch it
++++++++++++++++

If you compiled the packages, you have to source the workspace in which you have compiled the packages.
Otherwise, if you installed the packages using the package manager, you only have to source the ``/opt/ros/${ROS_DISTRO}/setup.bash``
file (or one of the other ``setup`` files if you are not using bash).

Then you can run:

.. code-block:: shell

  ros2 launch visp_tk_tutorials apriltag_tracker_bag_launch.py

When you start the launch file, the detector will be turned on, and you should see the result of
the detection on screen, which sould look like the following image:

.. figure:: images/apriltag_bag_expected_output.png
   :width: 90%
   :align: center


Code explanation
++++++++++++++++

Let's have a look at ``apriltag_tracker_bag_launch.py``:

First, we declare the parameters of the ``visp_apriltag`` node. See
`visp_apriltag documentation <../visp_apriltag/index.html#node-parameters>`__
for a detailed explanation of its parameters.

.. literalinclude:: /_code/launch/apriltag_tracker_bag_launch.py
  :language: python
  :lineno-match:
  :start-after: BEGIN_APRILTAG_ARGUMENTS
  :end-before: END_APRILTAG_ARGUMENTS

The important thing to notice is that the behavior of the ``visp_apriltag`` node if the launch file is launched
without any arguments is to consider that all the tags whose ID is ``0`` have a size of ``0.2315`` meter,
all the tags whose ID is ``1`` have a size of ``0.064`` meter and all the other tags have a size of ``0.2315`` meter.
Additionally, that the node will not publish any messages on the ``pose`` topic.

Then, we create the process that will read the rosbag in a loop manner:

.. literalinclude:: /_code/launch/apriltag_tracker_bag_launch.py
  :language: python
  :lineno-match:
  :start-after: BEGIN_ROSBAG_PLAYER
  :end-before: END_ROSBAG_PLAYER

Then, we create the ``visp_apriltag`` node, using the values of the launch arguments:

.. literalinclude:: /_code/launch/apriltag_tracker_bag_launch.py
  :language: python
  :lineno-match:
  :start-after: BEGIN_APRILTAG_NODE
  :end-before: END_APRILTAG_NODE

Finally, we ask to stop all the nodes once the ``visp_apriltag`` is killed by a right click on the window.

.. literalinclude:: /_code/launch/apriltag_tracker_bag_launch.py
  :language: python
  :lineno-match:
  :start-after: BEGIN_SHUTDOWN
  :end-before: END_SHUTDOWN

How to exploit the AprilTag detection?
--------------------------------------

When tags are detected in the image, an array of the ``AprilTagDetection`` message is published on the ``/<node_name>/tags_info``
topic:

.. literalinclude:: /_code/msg/AprilTagDetection.msg
  :linenos:

.. Note::

  If the message is not displayed, please refer to `the definition of the message present here. <../visp_tracker_common/interfaces/msg/AprilTagDetection.html>`__

The ``AprilTagDetectionArray`` has one such element for each detected tag.

Tips and Tricks: Tag pose not published
---------------------------------------

Several clues can show that the poses are not computed:

  - If you use these tutorial launch files, the tags borders are displayed but the frame is not projected in the image.
  - In the console, there are some error messages:

    .. code-block:: shell

      $ ros2 launch visp_tk_tutorials apriltag_tracker_live_v4l_launch.py
      ...
      [visp_apriltag_node-2] [INFO] [1790253340.305237753] [tracker_apriltag]: Receive image
      [visp_apriltag_node-2] [WARN] [1790253340.310646522] [tracker_apriltag]: Published RGB camera parameters are incorrect.
      [visp_apriltag_node-2] [WARN] [1790253340.340782250] [tracker_apriltag]: Published RGB camera parameters are incorrect.
      [visp_apriltag_node-2] [WARN] [1790253340.373742210] [tracker_apriltag]: Published RGB camera parameters are incorrect.
  - If you echo the topic ``/tracker_apriltag/tags_info``, you will see:

    .. code-block:: shell

      ...
      is_pose_valid: false
      pose:
          position:
          x: 0.0
          y: 0.0
          z: 0.0
          orientation:
          x: 0.0
          y: 0.0
          z: 0.0
          w: 1.0

It probably means that your camera is not calibrated. See for instance the documentation of the
`camera_calibration package <https://docs.ros.org/en/rolling/p/camera_calibration/doc/tutorial_mono.html>`__
to see how to calibrate your camera.

Then, you have to set the ``camera_info_url`` in order to point towards the file resulting from the calibration process.

.. code-block:: shell

  ros2 launch visp_tk_tutorials apriltag_tracker_live_v4l_launch.py camera_info_url:=</path/to/file>

Tutorial using a Realsense camera
---------------------------------

Purpose of this tutorial
++++++++++++++++++++++++

The purpose of this tutorial is to show how to configure a ``visp_apriltag`` node when using another sensor.
We chose to use a Realsense RGBD sensor because it is  fairly spread among the community.

How to launch it
++++++++++++++++
If you compiled the packages, you have to source the workspace in which you have compiled the packages.
Otherwise, if you installed the packages using the package manager, you only have to source the ``/opt/ros/${ROS_DISTRO}/setup.bash``
file (or one of the other ``setup`` files if you are not using bash).

Then you can run:

.. code-block:: shell

  ros2 launch visp_tk_tutorials apriltag_tracker_live_rs2_launch.py

The launch file accepts different arguments. To have the list and the explanations related to the
arguments, please run:

.. code-block:: shell

  ros2 launch visp_tk_tutorials apriltag_tracker_live_rs2_launch.py --show-args

If no image is received
+++++++++++++++++++++++

The launch file starts the ``realsense2_camera`` driver and the tracker, and the tracker subscribes to the topics
given by the ``*_topic_name`` launch arguments, which default to ``/camera/camera/...``. If the driver publishes on
other topics, the tracker waits for images that never come and nothing is displayed, without any error.

Depending on its version and on how it was built, ``realsense2_camera`` publishes either under the namespace and the
name of the node (``/camera/camera/color/...``) or under its namespace only (``/camera/color/...``), as the 4.54.1
version installed on some robots does. To check it, while the launch file is running:

.. code-block:: shell

  ros2 topic info -v /camera/camera/color/image_raw

If ``tracker_apriltag`` is the only node listed, with no publisher, look for the topics the driver publishes with
``ros2 topic list`` and give them to the launch file. For a driver that publishes under ``/camera/...``:

.. code-block:: shell

  ros2 launch visp_tk_tutorials apriltag_tracker_live_rs2_launch.py \
    rgb_image_topic_name:=/camera/color/image_raw \
    rgb_camera_info_topic_name:=/camera/color/camera_info

Code explanation
++++++++++++++++

We won't give a detailed explanation of this launch file, because nothing of importance changed except the
``realsense_camera`` node, which goes beyond the scope of this package.

Display of the object frame
---------------------------

When the tracking succeeds, the frame of the tag is displayed on the image, with its X, Y and Z axes in red,
green and blue. Its size and thickness can be changed with two launch arguments, accepted by all the launch files of
this package:

.. list-table::
   :header-rows: 1
   :widths: 25 15 60

   * - Launch argument
     - Default
     - Meaning
   * - ``frame_size_ratio``
     - ``0.3``
     - | Length of the axes, as a fraction of the diagonal of the tag
       | (its size given by ``tag_size_values`` times the square root of 2).
       | The axes are never shorter than 30 pixels, so that they stay
       | readable when the tag is far from the camera.
   * - ``frame_thickness``
     - ``2``
     - | Thickness of the axes, in pixels.

For instance:

.. code-block:: shell

  ros2 launch visp_tk_tutorials apriltag_tracker_bag_launch.py frame_size_ratio:=0.2 frame_thickness:=3
