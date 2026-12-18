# marker_server

Publishes a map of known (landmark) markers, e.g. ArUco markers placed in the environment, as
`marker_msgs/MarkerWithCovarianceArray`. The markers are read from a YAML file. The marker handling is also
available as a C++ library for other packages.

## Demo

Starts the node with [`config/marker_server/playground-180x300.yml`](config/marker_server/playground-180x300.yml) and RViz2 showing the
markers on `/marker/map`:

```bash
ros2 launch marker_server demo.launch.py
```

![RViz2 showing the marker map of playground-180x300.yml](res/screenshot_rviz_marker_server.jpg)

## Node `marker_server`

The node loads a markers file and publishes all markers as `marker_msgs/MarkerWithCovarianceArray` on `marker/map`,
every `publish_period` seconds (ROS timer on the node clock, so it follows `use_sim_time`). `header.frame_id` comes
from the file, `header.stamp` is the time of publishing.

```bash
ros2 run marker_server marker_server --ros-args -p markers_file:=/path/to/markers.yml
ros2 launch marker_server marker_map.launch.py
ros2 launch marker_server marker_map.launch.py namespace:=p1a use_sim_time:=true
ros2 launch marker_server marker_map.launch.py markers_file:=/path/to/markers.yml
```

| Parameter | Default | Description |
|---|---|---|
| `markers_file` | [`config/marker_server/playground-180x300.yml`](config/marker_server/playground-180x300.yml) of this package | markers file, read at startup |
| `publish_period` | `1.0` | [s] time between two messages, startup only |

The launch file has the arguments `namespace`, `markers_file`, `publish_period` and `use_sim_time`.

The node is also available as the composable node `marker_server::MarkerMapNode`.

## Markers file

Example: [`config/marker_server/playground-180x300.yml`](config/marker_server/playground-180x300.yml).

```yaml
frame_id: "map"
covariance: [0.0001, 0.0001, 0.0, 0.0, 0.0, 0.0025]  # sigma x, y: 0.01 m, sigma yaw: 0.05 rad
markers:
  - {id: 0, x: 0.00, y: 0.95, z: 0.08, yaw: -1.57, pitch: 1.57}
  - {id: 1, x: 1.45, y: 0.95, z: 0.08, yaw: -1.57, pitch: 1.57, covariance: [0.0004, 0.0004, 0.0, 0.0, 0.0, 0.01]}
```

Each marker pose is given by position `x`, `y`, `z` [m] and orientation `roll`, `pitch`, `yaw` [rad]
(R = Rz(yaw) · Ry(pitch) · Rx(roll)). `z`, `roll` and `pitch` are optional and zero if missing. With
`roll` = `pitch` = 0 the x-axis of the pose is the direction the marker face is looking.

The covariance of each marker is the optional top-level `covariance` of the file (zero if missing). A marker can
override it with its own `covariance`. Both are either 6 values, the diagonal (variances of x, y, z [m²],
roll, pitch, yaw [rad²]), or 36 values, the full 6x6 matrix row-major.

## Library

`marker_server::MarkersHdl` ([`markers_hdl.hpp`](include/marker_server/markers_hdl.hpp)) reads a markers file
into a `marker_msgs/MarkerWithCovarianceArray` and finds markers by id.

```cpp
#include "marker_server/markers_hdl.hpp"

marker_server::MarkersHdl markers;
markers.load("known_markers.yml");           // throws std::runtime_error on a bad file
const auto * m = markers.find(7);            // nullptr if there is no marker 7
```

To use it in another package:

```cmake
find_package(marker_server REQUIRED)
target_link_libraries(my_target PUBLIC marker_server::markers_hdl)
```

```xml
<depend>marker_server</depend>
```
