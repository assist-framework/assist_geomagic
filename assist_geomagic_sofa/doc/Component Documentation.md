<p>This page is generated automatically.</p><p>Here you can find all the components listed in the factory for the plugin <strong>assist_geomagic_sofa</strong>.</p>

 + \ref ComponentAssistForceFeedbackRigid3d


\defgroup Component Component


\defgroup ComponentAssistForceFeedback AssistForceFeedback
\ingroup Component


\defgroup ComponentAssistForceFeedbackRigid3d AssistForceFeedback<Rigid3d>
\ingroup ComponentAssistForceFeedback
<h2>Description:</h2>
<p>AssistForceFeedback
</p>
<hr/>
<details open>
<summary><strong><h3>Data</h3></strong></summary>
<div style='margin-left: 1em'>
<ul><li><strong>name</strong> (<em>std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> ></em>): object name</li><li><strong>printLog</strong> (<em>bool</em>): if true, emits extra messages at runtime.</li><li><strong>tags</strong> (<em>sofa::core::objectmodel::TagSet</em>): list of the subsets the object belongs to</li><li><strong>bbox</strong> (<em>sofa::type::BoundingBox</em>): this object bounding box</li><li><strong>componentState</strong> (<em>sofa::core::objectmodel::ComponentState</em>): The state of the component among (Dirty, Valid, Undefined, Loading, Invalid).</li><li><strong>listening</strong> (<em>bool</em>): if true, handle the events, otherwise ignore the events</li><li><strong>activate</strong> (<em>bool</em>): boolean to activate or deactivate the forcefeedback</li><li><strong>indice</strong> (<em>int</em>): Tool indice in the OmniDriver</li><li><strong>forceCoef</strong> (<em>double</em>): multiply haptic force by this coef.</li><li><strong>solverTimeout</strong> (<em>double</em>): max time to spend solving constraints.</li><li><strong>solverMaxIt</strong> (<em>int</em>): max iteration to spend solving constraints</li><li><strong>derivRotations</strong> (<em>bool</em>): if true, deriv the rotations when updating the violations</li><li><strong>localHapticConstraintAllFrames</strong> (<em>bool</em>): Flag to enable/disable constraint haptic influence from all frames</li></ul></div>
</details>
<details open>
<summary><strong><h3>Links</h3></strong></summary>
<div style='margin-left: 1em'>
<ul><li><strong>context</strong> : Graph Node containing this object (or BaseContext::getDefault() if no graph is used)</li><li><strong>slaves</strong> : Sub-objects used internally by this object</li><li><strong>master</strong> : nullptr for regular objects, or master object for which this object is one sub-objects</li></ul></div>
</details>


