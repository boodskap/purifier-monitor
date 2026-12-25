"""Water purifier monitor board for the shared indoor case. x and y are the case's own (as in case.part.txt)."""
from boardkit import Board, run
# It stops at x = 32 on both sides, so that the case's two end screws can still be turned beside it
b = Board("purifier_monitor", "Water purifier monitor board",
          outline=[(-32, 44.2), (-25.2, 44.2, 0), (-25.2, 41.7, 0.5), (32, 41.7), (32, 70.7), (-32, 70.7)],
          radius=0.6, holes=[(29.6, 43.9, 2.2), (-21.0, 43.9, 2.2), (-20.2, 59.6, 2.2)],
          notes=["Pins as in purifier_monitor.ino: D6 drives the water probe through R2, D0 measures it, D7 thermometer.",
                 "C3 keeps direct current out of the drinking water. Never bridge it or leave it out."])
b.core(xiao=(4.0, 57.0), wio=(22.6, 57.0), rot=0, d0="WATER", d6="DRIVE", d7="TEMPERATURE")
b.battery(plug=(-28.6, 48.0), fet=(19.2, 64.2), res=(24.0, 64.2))
b.radio_caps(c10u=(19.2, 60.4), c100n=(24.0, 60.4))
B = "Water probe: no direct current"
b.jst("J2", "XH", 2, "WATER", {1: "WATER", 2: "PROBE_RETURN"}, (-28.0, 56.0), 0, {1: "W", 2: "W"}, B)
b.res("R2", "4.7k", {1: "DRIVE", 2: "WATER"}, (-9.0, 61.0), 90, block=B)
b.cap("C3", "1uF", {1: "PROBE_RETURN", 2: "GND"}, (-27.4, 63.4), 0, "1206", "X7R 50 V", B)
B = "Thermometer (DS18B20)"
b.jst("J3", "XH", 3, "THERMOMETER", {1: "+3V3", 2: "TEMPERATURE", 3: "GND"}, (-14.0, 51.0), 0, {1: "3V", 2: "D", 3: "G"}, B)
b.res("R3", "4.7k", {1: "+3V3", 2: "TEMPERATURE"}, (4.0, 51.0), 0, block=B)
run(b)
