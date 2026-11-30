# Wearable Hairpin

Code for the **Wearable Hairpin Workshop** (WIGNYC Design Days, Indie Games x Wearables).
It shows big words on a tiny screen with twinkling sparkles. Two buttons change the word and the color.

Made for the **LILYGO T-Display S3** board. No coding experience needed.

## Quick start

1. Click the green **Code** button above, then **Download ZIP**, then unzip it.
2. Open the `hairpin_words` folder and double-click `hairpin_words.ino`. It opens in the Arduino IDE.
3. Follow the one-time setup below.
4. Edit your words (see "Make it yours"), plug in your board, and click **Upload**.

## One-time setup (on your laptop)

1. Install the **Arduino IDE** (free): https://www.arduino.cc/en/software/
2. Open **Boards Manager** from the side menu, search for **esp32** by Espressif Systems, and install it. This is a big download, so use good wifi.
3. Open **Library Manager**, search for **LovyanGFX**, and install it.
4. In the **Tools** menu, set:
   - Board: **ESP32S3 Dev Module**
   - USB CDC On Boot: **Enabled**
   - PSRAM: **OPI PSRAM**
   - Flash Size: **16MB**
5. Plug the board into your laptop with a USB-C cable and pick its port under **Tools > Port**.

## Make it yours

Open `hairpin_words.ino` and look for the section labeled **EDIT ME** near the top.

- **Words:** type your own between the quotes. Keep each one about 10 letters or less.
- **Font style:** the number after each word picks the font.
  - 1 = Bold, 2 = Gamer, 3 = Script, 4 = Fancy, 5 = Retro
- **Colors:** each color is a background and a text color, made from red, green, and blue numbers from 0 to 255.
- **Sparkles:** set `SPARKLES` to `false` to turn them off.

Then click **Upload** (the right arrow) and wait for "Done uploading."

## Using your hairpin

- **BOOT button:** next word
- **The other button:** next color

## Troubleshooting

- **Upload fails:** hold the **BOOT** button, plug in the USB cable, release BOOT, and try again. A different USB-C cable can also help. Some cables only charge and cannot send data.
- **Compile error about a library:** make sure **LovyanGFX** is installed, and that the board is set to ESP32S3 Dev Module.
- **Screen stays dark on battery:** unplug and replug the battery, and check that the plug is the right way around.

Happy making!
