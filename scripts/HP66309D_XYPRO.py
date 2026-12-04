#! /usr/bin/env python3.10
import pyvisa as visa
import sys
import time

if len(sys.argv) < 2 :
	filepath = "tmp.log"
#	print("bummer!")
#	exit(1)
else :
	filepath = sys.argv[1]

rm = visa.ResourceManager('@py')

instr = rm.open_resource('USB0::0x03eb::0x2065::HEWLETT-PACKARD_66309D_us39070974_A.02.03::0::INSTR')

print(instr.query("*IDN?"))

run = 1

f = open(filepath, "w")

while run :
	try:
		v = float(instr.query("MEAS:DVM:DC?"))
		i = float(instr.query("MEAS:CURR?"))
		line = "V: " + f"{v:6.2f}" + "  I: " + f"{i:6.3f}"
		print(line)
		if(i > 0.005 or v > 2.0) :
			f.write(line + "\n")
#		time.sleep(0.05)

	except KeyboardInterrupt:
		print("Bye")
		run = 0

instr.write("*CLS")
f.close()
exit(1)
