# Setup the Geomagic Touch
## Install Drivers
1. Download the latest Developer drivers for **OpenHaptics** and **Touch Device** on this [website](https://support.3dsystems.com/s/article/OpenHaptics-for-Linux-Developer-Edition-v34?language=en_US) (last accessed : 09/2026)
2. Extract files
3. For Touch Drivers, run the `install_haptic_driver` script (you might need to run `chmod +x install_haptic_driver`)
    The installer simply copies some files to `/usr/lib/libPhantom***.so`. \

## Verification
Running `bin/Touch_AdvancedConfig` should open a dialog where the serial number is clearly shown.

Running `bin/TouchCheckup` should open a dialog where a 3D model of the device and other information are shown.
Moving the stylus should update in real time the 3D model and all other information.

## Troubleshooting
### Running `bin/Touch_AdvancedConfig` doesn't find a connected device
1. Running `./ListCOMPortHapticDevices` will print `/dev/ttyACM#` where # is the COM number to access the device.\
2. Running `bin/Touch_HeadlessSetup dev=COM#` (replacing `#` by the previous number) will setup the device.\
3. A successful setup should print a message containing `Default Device (sn=###########)`, sn standing for "serial number"
    Write it down, so next time, you can directly run `bin/Touch_HeadlessSetup sn=###########`, which tends to me more reliable.
- It is possible that the script does not return. In this case, the following procedure can sometime help :
    1. Running `bin/Touch_HeadlessSetup dev=COM0` should print a success message, but with an empty serial number, proof of failure.
    2. Running again `bin/Touch_HeadlessSetup dev=COM#` should now work.
    3. If not, repeat 1 and 2 until it does, or wait a bit and repeat 1 and 2.

### End-effector's position is not updated
1. Unplug and plug back the device
2. It takes some time to find the device, it may be useful to redo the above steps.


