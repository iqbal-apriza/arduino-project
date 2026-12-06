# Arduino Projects
A collection of my arduino projects and experiments

## Notes of Arduino CLI Commands
To compile arduino sketch and place the output file into specified folder

    $ arduino-cli compile --fqbn arduino:avr:uno --output-dir build .

To upload .hex file into arduino

    $ arduino-cli upload -p /dev/ttyUSB0 -b arduino:avr:uno -i build/file.ino.hex -v

To compile and upload with one command

    $ arduino-cli compile --upload -p /dev/ttyUSB0 -b arduino:avr:uno .

If we want to export the hex too

    $ arduino-cli compile --upload -p /dev/ttyUSB0 -b arduino:avr:uno --export-binaries --output-dir build .

To display serial monitor into terminal

    $ arduino-cli monitor -p /dev/ttyUSB0 -c baudrate=9600