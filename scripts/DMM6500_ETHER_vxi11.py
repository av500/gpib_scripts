#! /usr/bin/env python3
import vxi11
import sys
import os
import time

scope_ip = "192.168.1.33" 

print("[scop] " + scope_ip)

instr = vxi11.Instrument("TCPIP::" + scope_ip + "::INSTR")

instr.write("*RST")

print("[IDN?] " + instr.ask("*IDN?"))

run = 1
while run :
	try:
		v = float(instr.ask(":READ?"))
		line = f"{v:6.4f}"
		print(line)
		time.sleep(0.1)

	except KeyboardInterrupt:
		print("Bye")
		run = 0

instr.ask("LOGOUT")


exit()

