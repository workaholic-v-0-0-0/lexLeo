LexLeo for Windows
==================

LexLeo is a virtual machine.

Installed contents
------------------

All paths are relative to the installation directory.

- bin\lexleo.exe
- config\lexleo.ini
- share\lexleo\firmware\boot.rom
- doc\README.txt
- doc\LICENSE.txt

Usage
-----

From the installation directory, run the following command.

    bin\lexleo.exe

Alternatively, add the installation bin directory to the PATH
environment variable and run the following command from a terminal.

    lexleo

Configuration
-------------

The application configuration file is located at

    config\lexleo.ini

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

    share\lexleo\firmware\boot.rom

If the selected ROM image cannot be read or is invalid,
virtual machine initialization fails.

Support
-------

Project repository

    https://github.com/workaholic-v-0-0-0/lexLeo

License
-------

GPL-3.0-or-later
