"""Concrete sensor board for the shared solar case. x and y are the case's own (middle of the base = 0, 0)."""
from boardkit import Board, run
# The left part of the tray stays free for the cable's wires, which come up through the tray there
b = Board("concrete_sensor", "Concrete sensor board", version="0.1", date="2026-12-26",
          outline=[(9.2, -20), (34, -20, 4.5), (34, 20, 4.5), (-17.9, 20), (-17.9, -8), (9.2, -8, 0)],
          notes=["Pins as in concrete_sensor.ino: D0 HIGH feeds the probes, D6 is the inner probe, D7 the outer one.",
                 "The probes only get power while they are read, so a wet or cut cable cannot drain the battery."])
# The radio boards' pins keep clear of the tray's two steel screw heads at (31, 15.5) and (31, -15.5): don't move them outward
b.core(xiao=(20.3, 9.6), wio=(20.3, -9.0), rot=-90, d0="PROBE_ON", d6="CORE", d7="SURFACE")
b.battery(plug=(-15.3, 14.0), fet=(13.9, 10.4), res=(14.1, 6.4))
b.solar(panel=(-7.8, 13.9), switch=(0.6, 13.9), zener=(16.7, -6.4), schottky=(20.3, -6.4), zener_rot=90, schottky_rot=90)
B = "Two temperature probes DS18B20"
# Four pins, so that it can't be mixed up with the panel's or the heat switch's plug
b.jst("J4", "XH", 4, "PROBES", {1: "PROBE_V", 2: "CORE_OUT", 3: "SURF_OUT", 4: "GND"}, (-10.6, 4.6), 0, {1: "V", 2: "C", 3: "S", 4: "G"}, B)
# Right at the plug, before any resistor: takes static and the spikes that lightning far away puts on the cable
b.add("U3", "Power_Protection:USBLC6-2SC6", "Package_TO_SOT_SMD:SOT-23-6", "USBLC6-2SC6", {1: "CORE_OUT", 2: "GND", 3: "SURF_OUT", 4: "SURF_OUT", 5: "PROBE_V", 6: "CORE_OUT"}, (-10.4, -3.8), 0, "USBLC6-2SC6", "Protection against static and surges for two wires, SOT-23-6", B)
b.res("R2", "4.7k", {1: "PROBE_ON", 2: "CORE"}, (4.6, 5.6), 0, block=B)
b.res("R3", "4.7k", {1: "PROBE_ON", 2: "SURFACE"}, (4.6, 2.9), 0, block=B)
b.res("R4", "100", {1: "CORE", 2: "CORE_OUT"}, (4.6, 0.2), 0, block=B)
b.res("R5", "100", {1: "SURFACE", 2: "SURF_OUT"}, (4.6, -2.5), 0, block=B)
b.res("R6", "47", {1: "PROBE_ON", 2: "PROBE_V"}, (4.6, -5.4), 0, "1206", B)
b.cap("C3", "100nF", {1: "PROBE_V", 2: "GND"}, (-3.4, -5.4), 0, "0805", "X7R 16 V", B)
b.radio_caps(c10u=(28.5, -6.0), c100n=(24.6, -9.2), rot10=90)
run(b)
