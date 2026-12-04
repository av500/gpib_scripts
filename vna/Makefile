all: dump

venv:
	python3.11 -m venv venv
	./venv/bin/pip install --upgrade pip
	./venv/bin/pip install python-vxi11 pyusb pyvisa-py
	./venv/bin/pip install numpy scikit-rf matplotlib

ft:	venv
	./venv/bin/python f_t.py

la_convert_raw: la_convert_raw.c
	gcc -o la_convert_raw la_convert_raw.c

screen_dump: screen_dump.c
	gcc -o screen_dump screen_dump.c

la:	venv la_convert_raw screen_dump
	./venv/bin/python la_get_raw.py raw.bin
	./la_convert_raw raw.bin pod.bin

sd: screen_dump
	./screen_dump pod.bin screen.ppm
	magick screen.ppm screen.png
	rm screen.ppm

dump: la sd

clean:
	-rm la_convert_raw screen_dump