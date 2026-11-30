# Wearable Electronic Pin 👾

Code for the **Wearable Pin Workshop** at **Indie Games x Wearables: Build, Play, Connect**
(Monday, November 30, Brooklyn, NY).
It shows big words on a tiny screen with twinkling sparkles. Two buttons change the word and the color.

Made for the **LILYGO T-Display S3** board. No coding experience needed.

## About the event

NYU Game Design Days, Women in Games NYC (WIGNYC), GUMBO Collective, and the German American Chamber of Commerce
New York (GACC NY) teamed up for an evening that pairs a hands-on wearable tech workshop with New York-made indie games.

- **6:00 to 7:30 pm:** Wearable tech workshop (this repo), open to the WIGNYC community
- **7:30 to 8:30 pm:** Presentations by game developers
- **8:30 to 9:30 pm:** Networking and dinner

Workshop led by Yafira Martinez and Hamna Faisal.

## What is in this repo

- `wearable_words/` is the **workshop sketch**: words, colors, fonts, and sparkles. Start here.
- `wearable_game/` is the **bonus sketch**: a black kitty you can pet, a jump game, and a title screen, all set in a lavender night sky.

Both use the same setup and the same two buttons.

## Quick start

1. Click the green **Code** button above, then **Download ZIP**, then unzip it.
2. Open the `wearable_words` folder and double-click `wearable_words.ino`. It opens in the Arduino IDE.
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

Open `wearable_words.ino` and look for the section labeled **EDIT ME** near the top.

- **Words:** type your own between the quotes. Keep each one about 10 letters or less.
- **Font style:** the number after each word picks the font.
  - 1 = Bold, 2 = Gamer, 3 = Script, 4 = Fancy, 5 = Retro
- **Colors:** each color is a background and a text color, made from red, green, and blue numbers from 0 to 255.
- **Sparkles:** set `SPARKLES` to `false` to turn them off.

Then click **Upload** (the right arrow) and wait for "Done uploading."

## Using your wearable pin

- **BOOT button:** next word
- **The other button:** next color

## Bonus: the kitty game

Want something extra? Open `wearable_game/wearable_game.ino` and upload it the same way. It has three modes:

1. **Kitty pet:** press the right button to pet the kitty and watch the hearts float up.
2. **Jump game:** press the right button to jump over mushrooms and crystals, and grab golden stars for bonus points.
3. **Player 1:** a title screen. Press the right button to change the sky colors. Change `PLAYER_NAME` near the top to put your own name on it.

The **BOOT button** switches between the three modes.

Heads up: a board holds one program at a time, so uploading the kitty game replaces the words sketch. Upload `wearable_words` again to switch back.

## Troubleshooting

- **Upload fails:** hold the **BOOT** button, plug in the USB cable, release BOOT, and try again. A different USB-C cable can also help. Some cables only charge and cannot send data.
- **Compile error about a library:** make sure **LovyanGFX** is installed, and that the board is set to ESP32S3 Dev Module.
- **Screen stays dark on battery:** unplug and replug the battery, and check that the plug is the right way around.

Happy making! 🎮 
