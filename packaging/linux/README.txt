LexLeo
======

LexLeo is a virtual machine.

Usage
-----

Run:

    lexleo

Configuration
-------------

The system-wide configuration file is located at

    /etc/lexleo/lexleo.conf

The following options are supported.

    [logger]
    log_path=

    [vm]
    rom_image_path=

If the configuration file is missing, the application uses its
default settings.

Logs
----

The log_path option specifies the destination of the application
log file.

If empty or omitted, the default log file path is used.

    $HOME/.local/state/lexleo/lexleo.log

When the log file is created, the application writes a probe
message to it.

ROM image
---------

The rom_image_path option specifies the binary firmware image
used to initialize the virtual machine's ROM.

If empty or omitted, the default ROM image is used.

    /usr/share/lexleo/firmware/boot.rom

If the selected ROM image cannot be read or is invalid,
virtual machine initialization fails.

Support
-------

Project repository:
https://github.com/workaholic-v-0-0-0/lexLeo

License
-------

GPL-3.0-or-later
