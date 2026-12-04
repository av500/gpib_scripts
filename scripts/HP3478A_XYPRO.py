#! /usr/bin/env python3.10
import pyvisa as visa
import sys
import time

if len(sys.argv) < 2 :
	print("bummer!")
	exit(1)
else :
	filepath = sys.argv[1]

rm = visa.ResourceManager('@py')

instr = rm.open_resource('USB0::0x03eb::0x2065::GPIB_01_950323130363518181B0::0::INSTR')

instr.write("D3M4 VOLT AMPS")

f = open(filepath, "w")

run = 1
while run :
	try:
		v = 11.7 + float(instr.query("F1R1N3Z0"))
		i = float(instr.query("F5R0N3Z0"))
		line = f"{v:6.3f}" + " " + f"{i:6.3f}"
		print(line)
		if(i > 0.005 or v > 2.0) :
			f.write(line + "\n")
		time.sleep(0.05)

	except KeyboardInterrupt:
		print("Bye")
		run = 0


instr.write("D1")
f.close()
