<p>This page is generated automatically.</p><p>Here you can find all the components listed in the factory for the plugin <strong>assist_geomagic</strong>.</p>

 + \ref ComponentassistgeomagicKalmanForceFeedback

 + \ref ComponentassistgeomagicGeomagic_Driver

 + \ref ComponentassistgeomagicKalmanForceFeedback3D


\defgroup Component Component


\defgroup Componentassist assist
\ingroup Component


\defgroup Componentassistgeomagic assist::geomagic
\ingroup Componentassist


\defgroup ComponentassistgeomagicGeomagic_Driver Geomagic_Driver
\ingroup Componentassistgeomagic
<h2>Description:</h2>
<p>Geomagic_driver</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>device</strong> (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): Device name</li><li><strong>positionBase</strong> (<em>assist::core::Rigid<3, double></em>): Position Base</li><li><strong>orientationTool</strong> (<em>assist::core::Quater<double></em>): Orientation Tool</li><li><strong>scale</strong> (<em>double</em>): Scale </li><li><strong>joint</strong> (<em>assist::core::Vec<6, double></em>): Out joints</li><li><strong>forceScale</strong> (<em>double</em>): Force scale</li><li><strong>max_device_force</strong> (<em>double</em>): Maximum force applied on device</li></ul><h3>Input Links:</h3><ul><li><strong>force_feedback</strong>: Link to ForceFeedback</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>force_feedback</b> : Link to ForceFeedback</li>
<li><b>position</b> : Out position</li>
<li><b>button1</b> : Button 1</li>
<li><b>button2</b> : Button 1</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>device</b> : Device name</li>
<li><b>positionBase</b> : Position Base</li>
<li><b>orientationTool</b> : Orientation Tool</li>
<li><b>scale</b> : Scale </li>
<li><b>joint</b> : Out joints</li>
<li><b>forceScale</b> : Force scale</li>
<li><b>max_device_force</b> : Maximum force applied on device</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistgeomagicKalmanForceFeedback KalmanForceFeedback
\ingroup Componentassistgeomagic
<h2>Description:</h2>
<p>KalmanForceFeedback</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>activated</strong> (<em>bool</em>): Activate / deactivate the filter</li></ul><h3>Input Links:</h3><ul><li><strong>force_feedback</strong>: Link to ForceFeedback</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>force_feedback</b> : Link to ForceFeedback</li>
<li><b>kalman_feedback</b> : Link to ForceFeedback</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>activated</b> : Activate / deactivate the filter</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


\defgroup ComponentassistgeomagicKalmanForceFeedback3D KalmanForceFeedback3D
\ingroup Componentassistgeomagic
<h2>Description:</h2>
<p>KalmanForceFeedback3D</p>
<hr/>
<details open>
<summary><strong><h3>Parameters & Links</h3></strong></summary>
<div style='margin-left: 1em'>
<h3>Parameters:</h3><ul><li><strong>name</strong> (<em>assist::core::BaseNode::NodeNameParam</em>): Name of the component</li><li><strong>printLog</strong> (<em>bool</em>): Print the log of the component on terminal</li><li><strong>activated</strong> (<em>bool</em>): Activate / deactivate the filter</li></ul><h3>Input Links:</h3><ul><li><strong>force_feedback</strong>: Link to ForceFeedback</li></ul><h3>Output Links:</h3><ul></ul><h3>InOutput Links:</h3><ul></ul><h2>Data List Input:</h2><ul></ul></div>
</details>
<hr/>
<details open>
<summary><strong>Python Binding</strong></summary>
<p><strong>Attributes</strong></p>
<ul>
<li><b>force_feedback</b> : Link to ForceFeedback</li>
<li><b>kalman_feedback</b> : Link to ForceFeedback</li>
<li><b>name</b> : Name of the component</li>
<li><b>printLog</b> : Print the log of the component on terminal</li>
<li><b>activated</b> : Activate / deactivate the filter</li>
</ul>
<p><strong>Methods</strong></p>
<ul>
<li><b>get_inoutput(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an inoutput link</li>
<li><b>get_input(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an input link</li>
<li><b>get_output(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
<li><b>get_param(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get  a pointer to a parameter of the task</li>
<li><b>print_tasks(ARGS...) </b> : from <i>assist_pylib_core</i><br>
 Get a pointer to an output link</li>
</ul>
</details>


