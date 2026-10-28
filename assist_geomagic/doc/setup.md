# Setup the Geomagic Touch
It is highly recommended that you read the whole page before proceeding to set up the Geomagic Touch as it can be quite tricky depending on your configuration.

## Install Drivers
1. Download the latest Developer drivers for **OpenHaptics** and **Touch Device** on this [website](https://support.3dsystems.com/s/article/OpenHaptics-for-Linux-Developer-Edition-v34?language=en_US) (last accessed : 09/2026)
2. Extract files on your computer (avoid doing it inside Assist's repos)
3. For Touch Drivers, run the `install_haptic_driver` script (you might need to run `chmod +x install_haptic_driver`) and follow the instructions.
    The installer simply copies some files to `/usr/lib/libPhantom***.so`. \
    Don't forget to reboot your computer !

## Connecting to the Geomagic Touch
The Geomagic Touch communicates through the `/dev/ttyACM*` files, but your linux login does not have the permission by default.
Run `sudo usermod -aG dialout $USER` to grant you permission.

To check if the Geomagic Touch is recognized by its driver, run `bin/Touch_AdvancedConfig`.
If a red bold "NOT CONNECTED" message appears, continue reading, otherwise you're good to go.

1. Running `./ListCOMPortHapticDevices` will print `/dev/ttyACM#` where # is the COM number to access the device.\
2. Running `bin/Touch_HeadlessSetup dev=COM#` (replacing `#` by the previous number) will set up the device.\
3. A successful setup should print a message containing `Default Device (sn=###########)`, sn standing for "serial number". 
    Write it down, so next time, you can directly run `bin/Touch_HeadlessSetup sn=###########`, which tends to me more reliable.
    - Very often, the script does not return or has an empty serial number. 
        In this case, try running the command without `dev=COM#` (or `sn=###########`), then run it again with the argument.
        You may need to do this a couple of times until a success message appear, at each reboot.
        
These scripts (2025 and before) are old and uses outdated  `stty` arguments.
If you are running Ubuntu 26 or later, you may encounter the error `stty: invalid argument '-iuclc'`.
In this case, you should create a shim (a script that overrides the default `stty` behavior) to get rid of these arguments.
Run `sudo touch /usr/local/bin/stty` to create the shim, and copy the following script in it :
```bash
#!/bin/bash
args=()
for a in "$@"; do
  case "$a" in
    -iuclc|-olcuc|-xcase|-lcase|-LCASE|-ofill|ofill) ;; *) args+=("$a") ;;
  esac
done
exec /usr/bin/stty "${args[@]}""
```
Give it the execution permission :
`sudo chmod +x /usr/local/bin/stty`
You should be able to run the script from Geomagic.

## Verification
Running `bin/TouchCheckup` should open a dialog where a 3D model of the device and other information are shown.
Moving the stylus should update in real time the 3D model and angular information.

