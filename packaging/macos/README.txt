LexLeo for macOS
================

LexLeo is a virtual machine.

Installed contents
------------------

- /usr/local/bin/lexleo
- /usr/local/etc/lexleo/lexleo.conf
- /usr/local/share/lexleo/firmware/boot.rom
- /usr/local/share/doc/lexleo/README.txt
- /usr/local/share/doc/lexleo/LICENSE.txt
- /usr/local/share/man/man1/lexleo.1

Usage
-----

Run the following command.

    lexleo

Configuration
-------------

The system-wide configuration file is located at

    /usr/local/etc/lexleo/lexleo.conf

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

When the log file is created, the application writes a probe
message to it.

ROM image
---------

The rom_image_path option specifies the binary firmware image
used to initialize the virtual machine's ROM.

If empty or omitted, the default ROM image is used.

    /usr/local/share/lexleo/firmware/boot.rom

If the selected ROM image cannot be read or is invalid,
virtual machine initialization fails.

Support
-------

Project repository

    https://github.com/workaholic-v-0-0-0/lexLeo

License
-------

GPL-3.0-or-later
