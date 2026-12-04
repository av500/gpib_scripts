import pyvisa
import sys

if len(sys.argv) < 2 :
	print("usage: la_get_raw filename.bin")
	exit();

rm = pyvisa.ResourceManager('@py')
la = rm.open_resource('USB0::0x03eb::0x2065::HEWLETT_PACKARD_1672D_0_REV_02.02::0::INSTR')

la.read_termination  = ""
la.write_termination = ""
la.timeout = 5000

print("connected to:", la.query("*IDN?").strip())

def read_exact_bytes(vna, total_bytes, chunk_size=512):
	buf = bytearray()
	while len(buf) < total_bytes:
		to_read = min(chunk_size, total_bytes - len(buf))
		print(str(len(buf)) + " / " + str(total_bytes) )
		buf.extend(vna.read_bytes(to_read))
	return bytes(buf)

la.write(":SELECT 1")
la.write(":SYSTem:DATA?")
header = read_exact_bytes(la, 10, chunk_size=10)
byte_count = int(header[2:10])
print(byte_count)
payload = read_exact_bytes(la, byte_count, chunk_size=512)

print(la.read()) # flush buffers

filepath = sys.argv[1]
with open(filepath, "wb") as f:
    f.write(payload)
    
exit()

