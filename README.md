# Water Purifier Monitor

A battery monitor for a home RO water purifier that you can print and build yourself. It measures how much is dissolved in the purified water (TDS), and warns when that stays higher than usual: a sign that the membrane is worn or that something leaks past it.

![The tee and probe in the purifier's tube, with the case beside it](docs/images/where_it_goes.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!CAUTION]
> **A good reading does not mean that the water is safe to drink.** Dissolved solids say nothing about germs, and too little about most poisons: water can hold bacteria, viruses, lead, arsenic, fluoride or pesticides in harmful amounts and still show a low number. This monitor only notices that your purifier's result has changed. Go on servicing the purifier on time, and have the water tested by a laboratory if you doubt it.

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.
>
> It has no approval for use with drinking water. Have someone qualified check the plumbing before you use it.

## What it does

- **Measures dissolved solids** every ten minutes, in the ppm that pocket TDS meters show, corrected for the water's temperature.
- **Warns when the water stays above your limit** for six hours. The first water after a night's rest is often higher for a moment, and that alone does not set it off.
- **Tells you when it can't measure**: no water at the probe, a broken wire or a failed thermometer.
- **Adds only two parts to the water's path**, a push-fit tee and a probe. [More below](#what-touches-the-water).
- **Runs for a long time on one charge.** The battery pack snaps out and charges from any USB charger. [More below](#battery).
- **Uses the home receiver or LoRaWAN.** It reports to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform. It can also report to a LoRaWAN gateway. You can switch later without opening it.

**It suits purifiers with an RO membrane.** UV and UF purifiers do not lower dissolved solids, so this monitor can't tell whether they work. It has no beeper: the warning comes from the receiver or your network.

## How it fits together

![Cutaway of the monitor on the wall: the probe's pins reach the water inside the tee, and the case sits beside it](docs/images/cutaway.png)

![Exploded view of the monitor with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought parts are simplified. The antenna, the wires inside, the screws, the foam and the magnetic contacts are left out.

## What touches the water

| Part | What to buy |
|---|---|
| Push-fit tee, ¼ inch | One marked for drinking water, with a certificate such as NSF/ANSI 61 or 58 that the seller can show |
| Water probe with a ¼ inch stem | One sold for RO purifiers. Ask the seller for a statement that its plastic and pins suit drinking water. Ordinary shop pages do not say |

Nothing else does. The steel thermometer lies outside against the tee, and the printed parts only hold the tee.

> [!CAUTION]
> - **Never let a printed part, solder, glue or sealant touch the water.** Push-fit joints need none.
> - Do not use the common two-needle TDS probe on a cable: it is made for dipping into a sample, not for a drinking-water tube.
> - **Never leave out the capacitor.** The probe is measured with a tiny current that changes direction 2,000 times a second. The capacitor blocks direct current, which would eat the pins and release metal into the water.
> - Wash your hands, keep the parts in clean bags until you fit them, and pour away the first full tank.

## Parts and cost

About **₹2,665** for one monitor, before delivery. The prices come from Indian shops' pages and search results in December 2026, and those marked "est." are our estimates. A certified tee can cost more. The home receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| Water probe, two pins, ¼ inch (6.35 mm) stem ([Robu](https://robu.in/product/water-quality-sensor-tds-water-quality-testing-probe/)) | 179 |
| Push-fit tee, ¼ inch, for drinking water | 100 (est.) |
| DS18B20 steel thermometer, 1 m cable ([Robocraze](https://robocraze.com/products/ds18b20-waterproof-digital-thermometer-sensor-probe)) | 64 |
| Ceramic capacitor 1 µF, 50 V, marked 105, pack of 10 ([KitsGuru](https://kitsguru.com/products/1uf-50v-monolithic-ceramic-capacitor-105-10pcs)) | 25 |
| Two resistors 4.7 kΩ | 5 (est.) |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which stops charging when the cell is too hot or cold. Nobody has made or tested that one yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| M2.5 × 8 mm screws: 3 pan head, 4 countersunk | 30 (est.) |
| Wall screws with plugs: two 4 mm pan head, two 3.5 mm countersunk | 15 (est.) |
| About 85 g of PETG or ASA filament | 90 (est.) |
| Wire, heat-shrink tube, 3 mm foam, mounting tape, cable ties (two 4.8 mm wide, three small), epoxy | 130 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

The [circuit board](#circuit-board) is optional and not in this sum.

You also need a pocket TDS meter once, to compare. They cost a few hundred rupees.

## Printing

> [!TIP]
> Measure what you bought before you print. The sellers do not state every size.
> - **Tee:** measure its round body, and change `tee_d` in [`holder.part.txt`](hardware/source/holder.part.txt). The V takes roughly 12 to 18 mm.
> - **Spring contacts and charger board:** change `contact_l` and `contact_w` in [`case.part.txt`](hardware/source/case.part.txt) and `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt).
> - **Battery cell:** the pack is made for 50 × 34 × 10 mm and leaves about 2 mm above it, because these cells swell a little with age. Do not press in a larger one.

Use PETG or ASA with 4 walls and 0.2 mm layers. Nothing needs supports, and the files already lie the right way up.

| File in [`hardware/stl`](hardware/stl) | Copies |
|---|---|
| `case.stl`, `lid.stl` | 1 each |
| `pack_shell.stl`, `pack_cover.stl` | 1 each, and 1 more of each for a spare pack |
| `tee_holder.stl` | 1 |

[`purifier_monitor_plate.3mf`](hardware/purifier_monitor_plate.3mf) holds the parts together, and [`purifier_monitor.step`](hardware/purifier_monitor.step) is for changing them in a CAD program.

## Wiring

![Wiring diagram with every part named](docs/images/wiring.png)

There is also a [PDF to print](docs/wiring_diagram.pdf).

| From | To |
|---|---|
| Battery pack +, − | XIAO BAT+, BAT− pads |
| First 4.7 kΩ resistor | Between D6 and D0 |
| Water probe, one wire | D0 |
| Water probe, other wire | GND **through the 1 µF capacitor** |
| Thermometer, red, black, yellow | 3V3, GND, D7 |
| Second 4.7 kΩ resistor | Between D7 and 3V3 |

> [!CAUTION]
> **Cut the XIAO's D0 pin before you join the two boards.** The radio board has its own 10 kΩ resistor from D0 to 3V3 and a small button from D0 to GND. If they stay connected, the water can't be measured, and the battery lasts less than half as long.

Work in this order:

1. Solder the battery lead to the BAT+ and BAT− pads under the XIAO. The radio board covers them later.
2. Cut the XIAO's D0 pin flush with its black strip, so that it can't enter the radio board. D0 is the first pin on the left with the USB socket at the top. If the strip isn't soldered on yet, pull that one pin out of it instead.
3. Join the two boards.
4. **Check with a meter, with no battery and no USB connected, and before anything is wired to D0:** measure the resistance between D0 on the XIAO and 3V3. It must not show about 10 kΩ. If it does, D0 still touches the radio board.
5. Solder the wires for D0 to the XIAO's own D0 pad, and then the rest as in the table.

The capacitor has to be a ceramic one, which has no plus and minus. The radio board uses D1 to D5 and D8 to D10, so leave those free.

## Circuit board

The pictures of the board are [at the top of this page](#water-purifier-monitor).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. The pictures show the radio boards simplified.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/purifier_monitor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**The files** are in [`hardware/pcb`](hardware/pcb): a KiCad 9 project, and in [`fabrication`](hardware/pcb/fabrication) the [files for the board maker](hardware/pcb/fabrication/purifier_monitor_gerbers.zip), the parts list, the placement list and the [circuit diagram as a PDF](hardware/pcb/fabrication/purifier_monitor_schematic.pdf). `board.py` and `fit.json` are the short description that the project was made from.

**To order:** 2 layers, 1.6 mm thick, lead-free finish. The shop's part numbers are left empty in the parts list, because we could not check them. The board maker can fit the small parts, or you solder them by hand. You always solder the three plugs and the two radio boards yourself.

| Plug | What goes in |
|---|---|
| BATTERY, JST PH with 2 pins | The two wires from the case's spring contacts. Plus and minus are printed on the board |
| WATER, JST XH with 2 pins | The water probe, either way round |
| THERMOMETER, JST XH with 3 pins | 3V: red, D: yellow, G: black |

Build it in this order:

1. Solder the small parts, then the plugs. **Never leave out or bridge C3**, the 1 µF capacitor: it keeps direct current out of the drinking water.
2. Solder a short, stiff wire to each BAT pad under the XIAO, standing straight down. Put the XIAO on with these wires through its two inner holes. Check that they touch nothing else, solder the 14 pins and then the two wires, and cut them short.
3. Solder two rows of 7 pins for the LoRa board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Before the battery comes near, check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Give it power from USB only, and load the program. Then pull out USB, check the battery's plus and minus with a meter, and plug it in.

**You don't cut the D0 pin when you use this board.** D0 does not reach the LoRa board here. For the same reason, never plug the LoRa board straight onto this XIAO.

**In the case,** the board lies on the three small posts, held by M2 × 5 mm screws. Longer ones would come through the back. Cut the soldered pins under the board to 2 mm or less. The board stops short of the two wall screws at the ends, so you can still reach them.

**Measure your radio kit before you order.** We assumed 8.5 mm for the height of the LoRa board's sockets and 1.2 mm for the thickness of both radio boards.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0** and **OneWire 2.3.8**. OneWire prints a "fallback mode" warning for this board, which is expected.
3. Open `firmware/purifier_monitor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

## Putting it together

First load the firmware and try everything on the table. **If you wired it by hand and the very first report shows `sensor_fault`, the D0 pin is still connected to the radio board**: go back to the [wiring steps](#wiring). Then hold the probe's pins in a glass of purified water and then in tap water. The second number should be much higher. Do not drink that water.

![Inside of the case, with the tee and its holder in front](docs/images/inside.png)

**The case**

1. Glue the spring half of the contacts into the case's tower, with its wires led out through the opening.
2. Bring in both cables. Put a small cable tie round each one just inside the wall, so that it cannot be pulled out.
3. Solder everything in the order given under [Wiring](#wiring), with the D0 pin cut and checked. Insulate every joint, and stick in the radio. Or fit the [circuit board](#circuit-board) and plug in the cables. Keep the antenna flat along a side wall. Leave the lid off for now.
4. Wire the pack: cell red to B+, black to B−, OUT+ and OUT− to the flat half of the contacts. Keep the cell's bare wires apart all the time, and do not solder onto the cell itself.
5. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover.

**The tee**

> [!WARNING]
> Unplug the purifier and shut its water before you open anything. If it is rented, under guarantee or on a service contract, ask the company first. A joint that is not pushed in fully can flood a kitchen.

![The tee tied into its holder, over the thermometer](docs/images/holder.png)

1. Find the thin tube that carries the **purified** water from the last filter to the tank or the tap. Do not use the inlet, the pump's side or the drain. The tube has to be ¼ inch (6.35 mm) outside.
2. Choose a place where the water rises through the tee, so that it stays full and air can leave. Dry pins give no reading.
3. Lead the two wide cable ties through the grooves under the holder. Fix the holder beside the purifier with mounting tape or two screws. Never drill into the purifier.
4. Lay the foam and the thermometer into the channel, and tie its cable to the tongue.
5. Shut the water, open the tap to let the pressure out, and cut the tube square with a sharp blade. Push both ends and the probe's stem into the tee up to the stop, and pull on each to check.
6. Close the two cable ties over the tee, snug and not tight.
7. Turn the water on. Keep a dry tissue under the tee for an hour, and look again the next day. Pour away the first full tank.
8. Fix the case where it stays dry, with **all four wall screws**, while the lid and the pack are off: two 4 mm pan head screws behind the pack, and two 3.5 mm countersunk screws at the two ends of the electronics. Then screw on the lid. "PURIFIER" reads upright when the cables leave downward. **Let the cables hang in a loop that is lower than the case.**
9. Put the pack in: tabs first, then press the other end down until it clicks.

The [Leak Sensor](https://github.com/boodskap/leak-sensor) on the floor below is a sensible companion.

## Setting it up

Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The monitor has its own card there. It reports every hour, and at once when a warning starts or ends:

| Name | Meaning |
|---|---|
| `dissolved_solids_ppm` | what is dissolved in the water. Left out when it can't be measured |
| `temperature_c` | the outside of the tee, close to the water's temperature |
| `alarm` | the water has stayed above your limit |
| `sensor_fault` | no water at the probe, a broken wire or no thermometer, for two hours. At once if the D0 pin was not cut |
| `battery_mv`, `battery_low` | its battery |

### Compare it once, or the number means little

Probes differ, so **the number is only a guess until you have compared it.**

1. Set `period_s` to 60. Let the purifier run for ten minutes.
2. Take a glass of the water that comes out, and measure it with a pocket TDS meter.
3. New `scale_per_mille` = old one × the meter's number ÷ the monitor's number. If the meter shows 60 and the monitor 45, 1000 becomes 1333.
4. Set `period_s` back to 3600. Repeat this after you clean or change the probe.

### Then set the limit

Measure for a few days while the purifier is in order, best just after a service, and set `high_ppm` to about one and a half times the usual number. The first value of 150 is only a start. Purifiers with a TDS adjuster or a mineral cartridge give more on purpose. For comparison, India's drinking-water standard, IS 10500, names 500 mg/l as the acceptable limit for dissolved solids.

### Settings

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 3600 | Time between reports |
| `high_ppm` | 150 | Too high above this |
| `alarm_delay_min` | 360 | How long it has to stay too high before it warns |
| `scale_per_mille` | 1000 | Corrects the reading, as above |

Change them on the receiver's web page, over LoRaWAN, or by USB: connect the XIAO, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`. Closing the Serial Monitor starts the monitor again.

> [!CAUTION]
> Once the probe is in the purifier, use only a laptop running on its own battery when you connect the XIAO by USB. A computer on mains power would otherwise be joined electrically to the water.

### When it warns

Measure a glass with a pocket meter first. If that is high too, have the purifier serviced: the membrane may be worn, or a seal may leak. A change in your tap water, such as a tanker's delivery, raises the number as well.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"high_ppm": 100}`. `{"link": "receiver"}` goes back to the home receiver.

## Battery

**Expected life: a little over a year on one charge.** This is a calculation and not a measurement. It takes about 3 mAh a day, half of it the cell's own loss, from about 1500 usable mAh. A weak radio link shortens it. **It counts on the [cut D0 pin](#wiring):** without the cut, the radio board's resistor would take about 5 mAh a day more, and leave about half a year.

There is no solar panel, because a kitchen is too dark for one. To charge:

1. Press the button at the pack's end toward the pack, and lift that end out. The cables and the tee stay where they are.
2. Plug in a standard USB-C cable and charger. It takes two to three hours.
3. Tabs in first, then press the other end down until it clicks.

The monitor watches nothing while the pack is out. The receiver says when the battery is low.

> [!WARNING]
> - Take the pack out to charge it, away from the purifier and the sink.
> - Charge where you can see it, on a hard, dry surface, at room temperature. The charger gets warm, so keep its slots open.
> - Do not carry a loose pack with keys or coins. Its contacts are live.
> - Do not use a swollen, dented, wet or unprotected cell.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.

## Limits and cautions

- **It measures one thing.** It does not see germs, a failed UV lamp, a used-up carbon filter, or which substances are in the water.
- **Accuracy is unknown.** In a computer model of the circuit the sums stay within 3% from 10 to 1,000 ppm. Real pins, dirt, air bubbles and temperature add to that, and nobody has measured by how much.
- **The thermometer is outside.** It follows the water slowly. An error of 1 °C changes the number by about 2%.
- **It sees only the water in the tee.** Between runs that water stands still, so a change shows with the next run.
- **Pins get dirty.** Compare with a pocket meter every few months.
- **Every added joint can leak.** Look at it from time to time.
- **The case is not waterproof.**
- **The strength of the case is only simulated.** With a 20 N pull (about 2 kg) in PETG at 40 °C, the battery pack's latch kept a factor of about 2.3 at its weakest place, and the case on its four wall screws about 8. A poor print can break earlier, so print one pack first and try its latch by hand. Fix the case where nobody pulls at it, and not on a ceiling.
- **Privacy.** Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the water purifier monitor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 235 x 170 x 90 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

This repository is a start for a company that wants to take it further.

- **Untested so far:** every print and fit, the wiring, the circuit board, the range, the battery life, the joint's tightness over months, and how well the number agrees with a laboratory's.
- **Improve:** a probe with its thermometer inside, made of materials with a drinking-water certificate; a second probe in the incoming water, to show what share the membrane removes; a flow switch, to measure only while water runs and to count litres for the filter change; one board that carries its own certified radio module, in place of the two bought radio boards; a splash-proof case.
- **Look at:** drinking-water approval of every wetted part (NSF/ANSI 61 and 58, and what BIS asks for RO purifiers in IS 16240); pressure and burst tests of the joints; equipment type approval for the radio in India (WPC); BIS registration for the lithium cell (IS 16046).

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/purifier_monitor`](firmware/purifier_monitor) | The program. `purifier_monitor.ino` and `purifier_logic.h` are about purifiers. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, and the source of the 3D model in `source`. `source/picture` lays the parts out for the pictures above |
| [`hardware/pcb`](hardware/pcb) | The circuit board: KiCad project, files for the board maker, parts list |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib) and [OneWire](https://github.com/PaulStoffregen/OneWire), which have MIT-style licenses too.
