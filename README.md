# Concrete Temperature Sensor

A small solar box that you can print and build yourself. It follows **the temperature inside fresh concrete** while it hardens. Two cheap probes are cast into the pour, one in the middle and one near the surface. It warns when the inside gets too hot, or too much warmer than the outside, because that is when thick concrete cracks. The box comes off afterwards and moves on to the next pour. It sends by LoRa to a [receiver](https://github.com/boodskap/lora-receiver) or to a LoRaWAN gateway, and the receiver can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform.

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes. Companies are welcome to take it further: see [To make this a product](#to-make-this-a-product).

**Who it is for:** builders, ready-mix and precast plants, bridge and road works, dam and water works, wind turbine foundations, and the engineers and laboratories that look after them. It suits thick pours, such as raft foundations, pile caps, pier caps and transfer beams.

> [!WARNING]
> **What it must not be used for**
> - **Deciding when formwork or props come off.** It measures temperature, not strength. That decision belongs to the engineer of the job. See [What it says about strength](#what-it-says-about-strength).
> - **Protecting people.** It is not a safety device or a certified instrument. Reports take minutes and can get lost.
> - **Explosive areas.** Never fit it where gas, solvent, fuel or dust could form an explosive mix.

## What it does

- **Reads two depths,** and works out the difference between them.
- **Warns when the inside is above 70 °C,** or more than 19 °C warmer than the outer probe. You can change both limits.
- **Says when a probe fails,** and never sends a made-up temperature.
- **Leaves only cheap parts in the concrete:** two probes, two printed clips and a short bar. The box is used again and again.
- **Switches the probes off between readings,** so a crushed or cut cable cannot drain the battery.
- **Runs on sunlight.** A small panel on top charges a 500 mAh battery inside.
- **Two ways to send.** The [LoRa Receiver](https://github.com/boodskap/lora-receiver) or a LoRaWAN gateway. You can switch later without opening the case.

```mermaid
flowchart LR
  C[Inner probe] -- cable --> A[Solar case on a bar or the formwork]
  S[Outer probe] -- cable --> A
  A -- LoRa --> R[Receiver]
  A -. or LoRaWAN .-> G[Gateway and network server]
  R --> D[Display and web page]
  R -- Wi-Fi --> B[Boodskap]
  G --> B
```

## Contents

[How it fits together](#how-it-fits-together) · [How it works](#how-it-works) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly) · [Before the pour](#before-the-pour) · [After the pour](#after-the-pour) · [Setting it up](#setting-it-up) · [LoRaWAN](#using-a-lorawan-gateway) · [Battery](#battery-life) · [Limits](#limits-and-cautions) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## How it fits together

![Cutaway of the concrete sensor: the solar case on an upright bar, and two probes on orange clips inside the concrete](docs/images/cutaway.png)

![Exploded view of the concrete sensor with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. The cable and the bars are shown short, and the probes closer together than in a thick pour. They show the [circuit board](#circuit-board); a hand-wired unit has the two radio boards stacked and loose resistors instead. Small details on the bought parts are simplified, and yours may look different.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

## How it works

Cement gives off heat while it hardens. In a thick pour the heat in the middle cannot get out, while the surface cools in the air. Two things can then go wrong:

- **Too hot inside.** Concrete that has been too hot in its first days can swell and crack months or years later.
- **Too big a difference.** The warm middle is larger than the cool skin, which pulls the skin apart.

The American Concrete Institute names [160 °F (70 °C) as the usual highest temperature and 35 °F (19 °C) as the usual largest difference](https://www.concrete.org/frequentlyaskedquestions.aspx?faqid=889) for mass concrete. The sensor starts with these two. **The engineer of your job decides which limits apply,** because they depend on the cement, the size and the local rules.

Every 15 minutes the sensor switches the probes on, reads one after the other and switches them off. One reading over a limit is enough for a warning. It ends when the inside is 2 °C below its limit and the difference 1 °C below its own. If a probe fails during a warning, the warning stays.

**Why the clips?** Steel leads heat much better than concrete. A probe that lies against a reinforcing bar is partly measuring the bar. The printed clip holds the sensing end of the steel tip about 6 cm to the side.

### What it says about strength

Warm concrete hardens faster than cold concrete. Engineers use this in the **maturity method** (ASTM C1074): they add up temperature and time, and compare the sum with a curve. That curve has to be made first in a laboratory, with test cylinders of **exactly the same mix**. A second sign of strength is needed too before a critical step.

This sensor gives the temperature record for such a calculation and nothing more. It does not work out strength. Radio reports can get lost, so the record can have gaps.

## Parts and cost

It costs about **₹2,850**, and each further pour about ₹250 for new probes, clips and half a plug. Prices are before delivery, seen in December 2026, so check them before you order. Those marked "est." are our estimates. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) costs about ₹3,100 and serves many sensors.

| Part | Qty | About ₹ |
|---|---|---|
| **Electronics** | | **2,109** |
| Seeed XIAO nRF52840 with Wio-SX1262 kit, antenna included ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1 | 1,519 |
| DS18B20 waterproof probe, 6 × 50 mm steel tip, 1 m cable ([Robocraze](https://robocraze.com/products/ds18b20-waterproof-digital-thermometer-sensor-probe)). [With 3 m of cable](https://robocraze.com/products/ds18b20-digital-temperature-sensor-probe-with-3m-waterproof-cable-7semi) about ₹305 each | 2 | 128 |
| LiPo cell 503035, 3.7 V 500 mAh, with protection board (price of a similar cell) | 1 | 299 |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 1 | 39 |
| Solar panel, 5 V 60 mA, 68 × 37 mm ([iFuture](https://ifuturetech.org/product/0-3w-5v-60ma-solar-panel-with-wire/)) | 1 | 75 |
| KSD9700 heat switch, 40 °C, normally closed ([iFuture](https://ifuturetech.org/product/ksd9700-250v-5a-plastic-thermostatic-temperature-switch-nc-40-c/)) | 1 | 25 |
| 1N5819 Schottky diode ([Quartz Components](https://quartzcomponents.com/products/1n5819-shottky-barrier-diode)) | 1 | 3 |
| 1N4733A zener diode, 5.1 V 1 W ([pack of 5](https://www.electroncomponents.com/5V1-Zener-Diode-1W-IN4733)) | 1 | 15 |
| Resistors: 4.7 kΩ (2), 47 Ω (1) | | 6 (est.) |
| **Cable and fixing** | | **284** |
| PG9 nylon cable gland with its nut, for 4 to 8 mm ([Flyrobo](https://www.flyrobo.in/pg9-waterproof-ip68-nylon-plastic-cable-gland-connector)) | 1 | 14 |
| Outdoor cable, 4 cores, round, 5 to 8 mm thick | 2 m | 80 (est.) |
| Waterproof plug and socket with wires, 4 pins, IP65 or better, with a screw ring. We found no Indian price for a cheap one | 1 pair | 150 (est.) |
| Two outdoor cable ties up to 7.5 mm wide for the case, or four 4 × 40 mm pan head screws. Eight small ties for the probes | | 40 (est.) |
| **Printing and assembly** | | **450 (est.)** |
| ASA, about 160 g, and PETG, about 35 g; small screws as below; neutral-cure silicone, foam tape and soft foam that do not conduct, insulating tape, thin wire, heat-shrink with glue inside | | 450 |

A bar offcut of 8 to 25 mm to carry the probes comes from the site.

**Screws**, all stainless steel:

| Screw | Qty | For |
|---|---|---|
| **M2.5 × 14 mm** pan head | 3 | Tray to base. Do not use 10 mm here: they barely grip, and the boards could shift onto the battery |
| M2.5 × 10 mm pan head | 4 | Hood |
| M2.5 × 12 mm countersunk, with plain nuts | 4 | Sunshade to hood |
| M2.5 × 14 mm pan head | 4 | Shelf to base, from below. Longer ones can come through beside the battery |

## Printing

The STL files in [`hardware/stl`](hardware/stl) are already turned the right way up, and by our check none needs supports. Two 3MF files hold everything, with the settings below: [the case in ASA](hardware/case_asa.3mf) and [the clips in PETG](hardware/probe_clips_petg.3mf). [The STEP file](hardware/concrete_sensor.step) is there for changes in CAD, and [`hardware/source`](hardware/source) has the design in text form.

| File | Copies | Walls, infill | |
|---|---|---|---|
| `shelf_mount` | 1 | **6, 50%** | ASA. Carries the case and holds the cable's gland. For an upright bar of 12 to 34 mm, or a flat board. Prints upside down. The same as the [loop reader's](https://github.com/boodskap/loop-reader) |
| `base`, `sunshade` | 1 each | 4, 30% | ASA. The solar case, shared with other sensors. This base has an 8.5 mm cable hole, so do not take one from another sensor |
| `hood` | 1 | 4, 20% | ASA |
| `tray` | 1 | 3, 40% | ASA |
| `spacer_print_4` | 4 | solid | ASA |
| `wire_sleeve` | 1 | solid | ASA |
| `probe_clip_print_2` | 2 for each pour | **4, 60%** | PETG or ASA, not PLA. Stays in the concrete. Prints standing on its lower end |

Use a 0.4 mm nozzle and 0.2 mm layers. Do not print the shelf or the clips with fewer walls or less infill, and do not use one whose layers come apart.

## Wiring

There are two ways to build it: wire it by hand as shown here, or use the [circuit board](#circuit-board). The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

### First cut the D0 pin

Do this **before you join the XIAO and the radio board**. Here D0 gives the probes their power. By Seeed's board files, the radio board has a 10 kΩ resistor from D0 to 3V3 and a button from D0 to GND. The resistor would keep a little power on the probes, and pressing the button would short D0.

1. Hold the XIAO with its USB socket at the top. D0 is the first pin on the left. Cut that one pin flush with its black strip, so that it cannot enter the radio board. If the strip is not soldered yet, pull that pin out of it instead.
2. Solder the battery socket's lead to the BAT pads under the XIAO, because the radio board will cover them. Solder a wire to D0 on the XIAO itself.
3. Join the two boards. With no battery, no USB and nothing else on the D0 wire, measure between D0 and 3V3. **The meter must not show about 10 kΩ.** If it does, the pin still touches.

### Connections

| From | To |
|---|---|
| Panel + | Heat switch, first leg |
| Heat switch, second leg | 1N5819, plain end |
| Heat switch, second leg | 1N4733A zener, striped end |
| 1N5819, striped end | XIAO 5V |
| 1N4733A zener, plain end | GND |
| Panel − | GND |
| Battery +, through the plug | XIAO BAT+ pad |
| Battery −, through the plug | XIAO BAT− pad |
| D0 | 47 Ω, then core **V** of the cable |
| 4.7 kΩ | Between V, after the 47 Ω, and D6 |
| 4.7 kΩ | Between V, after the 47 Ω, and D7 |
| D6 | Core **C** of the cable: the inner probe |
| D7 | Core **S** of the cable: the outer probe |
| GND | Core **G** of the cable |

**On the probes' side of the waterproof plug:**

| Core | To |
|---|---|
| V | Both probes' VDD, usually red |
| C | The inner probe's data, usually yellow |
| S | The outer probe's data, usually yellow |
| G | Both probes' GND, usually black |

Some probes have other wire colors, so check the seller's page. The radio board uses D1 to D5 and D8 to D10, so leave those free. **Do not join the probes' supply to 3V3 or the battery:** a cable that is crushed in the concrete could then drain or short them.

## Circuit board

The pictures of the board are [further up, beside the other pictures of the product](#how-it-fits-together).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. The pictures of the radio boards are simplified.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it. This is version 0.1.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/concrete_sensor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**What is different from the hand wiring**

- The D0 pin does not have to be cut, because D0 is not joined to the LoRa board here.
- A transistor (Q1) is meant to keep a reversed battery away from the XIAO. Still check the polarity with a meter.
- A surge protection chip (U3, USBLC6-2SC6) sits at the probes' plug, with 100 Ω in each data line (R4, R5). It is meant for static and distant lightning, not for a direct or near strike.
- The battery, panel, heat switch and probes have plugs of their own size or number of pins.

**Files**, all in [`hardware/pcb`](hardware/pcb):

| File | For |
|---|---|
| `concrete_sensor.kicad_pro`, `.kicad_sch`, `.kicad_pcb` | Editing in KiCad 9 |
| [`fabrication/concrete_sensor_gerbers.zip`](hardware/pcb/fabrication/concrete_sensor_gerbers.zip) | The board maker |
| [`concrete_sensor_parts_list.csv`](hardware/pcb/fabrication/concrete_sensor_parts_list.csv), [`concrete_sensor_placement.csv`](hardware/pcb/fabrication/concrete_sensor_placement.csv) | Assembly. Whoever orders fills in the shop's part numbers and looks at each part's direction in the maker's preview |
| [`concrete_sensor_schematic.pdf`](hardware/pcb/fabrication/concrete_sensor_schematic.pdf), [`concrete_sensor_assembly_drawing.pdf`](hardware/pcb/fabrication/concrete_sensor_assembly_drawing.pdf) | Reviewing and building |
| `concrete_sensor.step` | The board in 3D |
| `board.py`, `fit.json` | How the board was made and checked against the case |

**To order:** 2 layers, 1.6 mm thick, lead-free finish. The maker can fit the small parts. The plugs and the two radio boards are soldered by hand. The board is not in the cost table, because we have not asked for prices.

| Plug | Type | For |
|---|---|---|
| BATTERY | JST PH, 2 pins | The battery. Its + and − are printed beside it. The plug pair in the parts list above is another type |
| SOLAR | JST XH, 2 pins | The panel |
| HEAT SW | JST XH, 3 pins | The heat switch, on the two outer pins |
| PROBES | JST XH, 4 pins | The cable: **V, C, S, G** as printed, the same letters as in the wiring table |

**Putting it together**

1. Solder the small parts, or have the board maker do it, then the four sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Plus and minus are marked on the XIAO and on the board. Put the XIAO on with the wires through the two inner holes. Check that they touch nothing else, solder the 14 pins and then the two wires, and cut them to 2 mm or less.
3. Solder two 1 × 7 pin rows for the LoRa board, and plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Power it by USB first, without the battery, and load the program. Then unplug the USB, check the battery's polarity with a meter, and plug the battery in.

**In the case:** use no screws for the board, because the battery is right below. The tray's cable tie slots cannot hold it either: use tape and a foam pad.

1. **Cut every pin under the board to 2 mm or less.** Put insulating tape over the heads of the tray's three steel screws. Two of them lie right under the board, and a long pin that touches one could cause a short.
2. Lay the board on the tray on 2.5 mm thick foam tape that does not conduct. The wires come up through the opening in the corner that the board leaves free.
3. Stick a pad of soft foam that does not conduct, about 10 × 12 mm and 7 mm thick, on the flat top of the LoRa board. It goes between the two rows of pin tips, at the end away from the button. In our 3D model the gap from there to the hood's roof is 5.7 mm. Measure yours, and take foam that is 1 to 1.5 mm thicker than your gap.
4. Close the hood. It should touch the pad lightly and so keep the board down. If you have to press the hood to close it, the pad is too thick.

**Not confirmed from a maker's drawing:** the height of the LoRa board's sockets (we took 8.5 mm) and the thickness of both radio boards (1.2 mm). Compare them with your parts before you order.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **On a hand-wired unit, cut the [D0 pin](#first-cut-the-d0-pin) before you join the boards. Always fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0** and **OneWire**.
3. Open `firmware/concrete_sensor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly. Do that too when the solar panel is plugged in: to save power the sensor turns its USB part off in the sun, and looks for a computer only every ten minutes. Or unplug the panel first.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

A green light on the XIAO blinks once when it starts. Five red blinks mean that the radio was not found.

## Assembly

On a hand-wired unit, first [cut the D0 pin](#first-cut-the-d0-pin). Load the firmware. Finish all soldering before the battery goes into the case. If the battery's plug is the wrong way round for yours, change it **one wire at a time**, so that the two bare ends can never touch.

1. Put the gland through the shelf from below, with its nut in the pocket on top, and tighten it. Screw the shelf to the base from below with four **M2.5 × 14 mm** screws, snug and no further.
2. Take the outer jacket off the last 120 mm of the 2 m cable. Push it up through the gland until the jacket ends just above the nut, and lead **only the four thin wires** through the base and up through the tray's corner opening. Tighten the gland's cap, and pull on the cable by hand: it must not slip.
3. Tape the battery to the base with the heat switch touching it. Screw the tray over them with **three M2.5 × 14 mm** screws. No wire may be pinched, or lie across the battery.
4. Join the four wires, and write down which color is **V**, **C**, **S** and **G**.
5. Lay the circuit board on the tray [as described above](#circuit-board). For a hand-wired unit, lay the radio stack on 2.5 mm foam tape that does not conduct, and stick a pad of soft foam on it, 1 to 1.5 mm thicker than the gap to the hood's roof and clear of the sunshade's nuts. Do not put cable ties round the tray.
6. Stick the LoRa antenna flat inside the hood's long wall.
7. Screw the sunshade to the hood through the four spacers with the M2.5 × 12 mm screws and nuts. Bond in the panel, and seal its edge, the wire sleeve, the screws and the cable's hole in the base with neutral-cure silicone. Let it dry for a day.
8. **Fit one half of the waterproof plug to the end of the cable.** Give the case the half whose contacts are hidden, always the same one, and note which pin is V, C, S and G. Cover each joint with heat-shrink of its own and the whole with glue-lined heat-shrink.
9. Check the battery's + and − with a meter, plug it in, and close the hood with four M2.5 × 10 mm screws.

### A set of probes, one for each pour

10. Choose the length first. The plug must end up **outside** the concrete, at least 10 cm from it. For deep pours take probes with 2 or 3 m of cable. Do not put a joint inside the concrete.
11. Join two probes to the other half of the plug, [as in the table](#connections). Cover the joints as in step 8.
12. **Test the set.** Plug it in and stand both steel tips in a glass of water. After ten minutes both readings should be within about 1 °C of each other. In melting ice both should show about 0 °C.
13. **Find out which is which.** Take both out, and hold one tip in your hand. If `core_temperature` goes up, that is the inner probe. Mark both cables next to the tip and next to the plug.

## Before the pour

Ask the engineer of the job **where the probes go**, and whether an extra bar and two plastic clips are allowed there.

1. Take a bar offcut of 8 to 25 mm. Put a printed clip on it for each probe, with two small cable ties round clip and bar, or with binding wire.
2. Lay each probe in its clip so that **15 mm of the steel tip stands out**. Hold it with two small ties in the notches. The cable bends up beside the bar.
3. Place the clips at the right depths:

| Probe | Where |
|---|---|
| Inner | In the middle of the thickness, away from edges and cooling pipes |
| Outer | About 40 to 50 mm below the nearest surface that is open to the air, at the same spot |

4. Tie the bar to the reinforcement. **It must end below the surface with the full concrete cover over it,** so that nothing sticks up and no steel is left to rust. The clips must keep that cover too.
5. Tie both cables along the bars every 20 to 30 cm, on the underside if you can, with a little slack. Bring them out in one place. Put a piece of hose round them where they leave the concrete.
6. Fit the case to an upright bar of 12 to 34 mm with two outdoor cable ties, or to the outside of the formwork with four 4 mm **pan head** screws. Countersunk heads can split the print. The panel should see the sun, and the case must be out of the way of the hose, the skip and people. Do not hang it where it could fall on somebody.
7. **Tie the cable to the same bar, not more than 10 cm below the case.** Then a tug pulls on the bar and not on the gland. Keep the plug off the ground and out of the wet concrete, and let it hang so that water drips off.
8. Take a reading and write down the time, the depths and the numbers before the concrete comes.
9. **Tell the crew** where the probes are, and mark the place. Nobody should pour straight onto them, or touch them with the vibrator.

> [!CAUTION]
> **Upright bars can kill somebody who falls on them.** Leave the protective caps on, and put one back on the bar that carries the case. Follow the site's safety rules. Never lean over open formwork to read or fix this sensor. Wet concrete burns the skin, so wear gloves.

## After the pour

- Both readings should start near the temperature of the fresh concrete. Then the inner one climbs, often for one to three days or longer in a thick pour.
- **On a warning, tell the engineer.** What to do depends on the job. Pulling off covers or pouring on cold water can make a big difference bigger.
- Keep on measuring until the engineer says that the inside has cooled enough.
- **To take the case away,** open the waterproof plug, put a cap or tape on both halves, and cut the ties. Do this before the formwork comes off if the case is on it.
- **Then close the hole.** Cut the cables back below the surface, about 20 mm deep, and fill the spot with repair mortar. A cable that is left sticking out can lead water to the steel. In tanks, basements and other watertight works, ask the engineer first how cables may leave the concrete at all.
- Check the shelf before each new use. Replace one that has cracked, bent or turned chalky.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) with its **current firmware**: versions from before 26 December 2026 do not know this product. The sensor gets its own card on the receiver's web page.
2. Open the card's settings, and give it a name that says where it is, such as "Raft, grid C4".

| Setting | At first | What it does |
|---|---|---|
| `high_c` | 70 °C | Warn when the inside is hotter. 125 turns it off |
| `high_difference_c` | 19 °C | Warn when the inside is warmer than the outer probe by more than this, 1 to 60. **Ask the engineer for both limits** |
| `period_s` | 900 | Seconds between readings and reports |

It reports:

| Name | Meaning |
|---|---|
| `core_temperature` | The inner probe |
| `surface_temperature` | The outer probe |
| `temperature_difference` | Inner minus outer |
| `alarm` | One of the two limits is passed. The temperatures show which. It is left out when a probe is silent and there was no warning before |
| `sensor_fault` | A probe does not answer. Its temperature and the difference are then left out |
| `temperature_c` | Inside the case, not the concrete |
| `battery_mv`, `charging`, `battery_low` | Its battery |

A probe cable that has been cut or pulled out shows as `sensor_fault`. So does the time when the case is not plugged in.

### Settings over USB

Open the hood in a dry place, connect the sensor by USB and open the Arduino IDE's Serial Monitor at any speed, with line ending "New Line". Type `help` for the commands and `show` for the settings, for example `set high_c 65`. Close the Serial Monitor and the sensor starts again with them.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The home receiver is not a LoRaWAN gateway. The firmware is set to India's IN865 band. For another country, change `LORAWAN_REGION` in `config.h`, and check that your antenna and the home receiver's frequency are allowed there.

1. Connect the sensor by USB as [above](#settings-over-usb) and type `show` to see its DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks. It gives the same names as the table above.
3. To pass readings on to Boodskap, follow the LoRaWAN steps in your Boodskap Space.

A sensor that has its keys can also be moved from the receiver's web page. If it cannot join in six tries, it comes back to the receiver by itself.

Settings can be changed with a downlink on port 1. The sensor takes it after its next reading.

| JSON, with the formatter | Bytes | What it does |
|---|---|---|
| `{"period_minutes": 30}` | `00 01 90 1C` | Minutes between reports, 1 to 720 |
| `{"high_c": 65}` | `00 26 82 01` | Warn when the inside is above 65 °C |
| `{"high_difference_c": 15}` | `00 51 1E` | Warn at more than 15 °C difference |
| `{"link": "receiver"}` | `02` | Go back to the receiver |

The sensor keeps within 30 seconds of sending a day, which is The Things Network's fair use limit. On a slow link it therefore reports less often than you asked.

## Battery life

**This is an estimate. Nothing has been measured.** With a report every 15 minutes to the receiver, the sensor should use about 4 to 5 mAh a day, nearly all of it for the radio board. A 500 mAh cell would then last **about three months without sun**, longer than most pours need. LoRaWAN over a long distance uses more. In direct sun the panel should refill a day's use within an hour.

Below 3.55 V it reports only once an hour. Below 3.3 V it **sends nothing and gives no warnings** until it is charged. So charge it before a pour, and look into it when the receiver has not heard from it for a while. The heat switch stops charging by the sun above 40 °C, but not charging by USB. Charge it dry, on a surface that cannot burn, and with somebody near.

## Limits and cautions

- **Not a safety device, not a strength test:** see [the top of this page](#concrete-temperature-sensor).
- **Two spots only.** A corner in the wind or a thicker place can behave differently. Large pours need several sensors.
- **The hottest spot may be elsewhere.** The real highest temperature can be above what the inner probe shows.
- **Accuracy.** The DS18B20's maker states ±0.5 °C from −10 to 85 °C, so the difference can be wrong by 1 °C. Many probes sold cheaply hold copies of the chip. Test every set in ice and in warm water.
- **Probes in concrete.** These probes are not made for this. Wet concrete is alkaline and heavy, and we have not tried how many survive. Where the record matters, cast in a second set.
- **The probe's cable** is usually PVC. One seller advises to stay below 100 °C.
- **Lightning and power lines.** Reinforcement and long cables pick up surges. Do not work on it in a thunderstorm. Never tie the case or cable to a bar that is used for welding.
- **Rain and water.** The case sheds rain but is not sealed. Do not hose it down with the curing water. No test for its rating was made.
- **Strength is only simulated.** Our goal was an estimated margin of 2. The shelf, in ASA at 60 °C with the settings above, gave 3.2 to 5.7 for a brief 100 N (about 10 kg) at the top of the case on a board, and 3.9 to 4.8 strapped to a 12 mm bar. A sudden tug of 200 N on the cable gave **2.0, just the goal**, which is why the cable is tied to the bar. The probe clip, in PETG at 40 °C, gave 3.6 to 3.8 for 50 N at the end of its arm. We do not know how hard falling concrete really pushes. No print was tested, and one with badly bonded layers can break at about 60% of that. Screws, ties, the gland's grip and the case were left out.
- **Battery.** Do not use a swollen, dented or unprotected cell. If the case has been crushed, take it outside and do not charge it.
- **Privacy.** Readings to the receiver are signed, so they cannot be forged without your key, but anybody in range can read them. LoRaWAN encrypts them.
- **Radio rules.** The link to the receiver uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the concrete sensor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 260 x 230 x 125 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

This design is free to take and improve. What we would do next:

**Test what is untested**

- Ten sets of probes in real test blocks: how many live through pouring, vibrating and four weeks in the concrete.
- The readings beside a calibrated thermocouple logger in the same block, with and without the clip.
- The clip under falling concrete, and whether it leaves a hollow behind it.
- The shelf, printed, loaded until it breaks, and after a year in the sun. The cable's pull in a real gland.
- Radio range between steel, cranes and formwork, rain, a hot day, and battery life in shade.

**Improve**

- Make a probe for casting in: one moulded piece without a joint at the steel tip, with a cable that stands alkali.
- Keep the readings on the unit and send the missing ones later, so that the record has no gaps.
- Work out maturity from a laboratory curve entered for each mix, checked by an engineer.
- Read more depths on one cable, and the air temperature beside the pour.
- Warn before the limit is reached, from how fast the inside heats up.
- Mould the case with a seal (IP66 or better) and an M12 connector.
- Make one board with its own certified radio module, in place of the carrier board and the two bought ones. Give every unit its own radio key at the factory.

**Standards and approvals to look at** (a starting point: we have not checked the design against them)

| Subject | Where to look |
|---|---|
| Thick pours and heat | ACI 301 and ACI 207, IS 456 and IS 14591 in India, EN 13670 in Europe |
| Strength from temperature | ASTM C1074 |
| Thermometers | Calibration by an NABL laboratory in India |
| Items cast into concrete | The cover rules of the design code, approval by the engineer |
| Water and dust | IEC 60529 (IP rating) |
| EMC and surges | IEC 61326-1, IEC 61000-4-5, EN 301 489 |
| Radio | Equipment type approval from the WPC wing in India, EN 300 220 in Europe, FCC Part 15 in the USA, which uses another band |
| Battery | IS 16046 / IEC 62133-2 and India's BIS registration, UN 38.3 for transport |
| Materials and waste | RoHS, India's e-waste and battery waste rules |
| Connected products | ETSI EN 303 645, LoRaWAN certification by the LoRa Alliance |

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/concrete_sensor`](firmware/concrete_sensor) | The program. `concrete_sensor.ino` and `concrete_logic.h` are about concrete. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the source of the 3D model, and the [circuit board](hardware/pcb) |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib) and [OneWire](https://github.com/PaulStoffregen/OneWire), which have MIT-style licenses too. The 3D models of standard parts in the circuit board's STEP file come from [KiCad's library](https://gitlab.com/kicad/libraries/kicad-packages3D) (CC BY-SA 4.0, with an exception for designs).
