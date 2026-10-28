# Geomagic sub-plugin
This sub-plugin provides an assist node to communicates with a Geomagic Touch haptic interface.\
Information to set up the Geomagic Touch can be found [here](doc/setup.md).

The `Touch` class inherit from the `Haptic` class (provided by the `assist_haptics` plugin).\
Thus, general information on how to operate the Touch Device through this assist node are accessible on the `assist_haptic` plugin's documentation.\
However, 3 specific parameters are provided :\
- `device_name` is the device's name used by the driver to find the interface and can be parametrized by running the `bin/Touch_AdvancedConfig` tool.
- `button1` and `button2` are two `bool` that indicates if buttons on the stylus are pressed.