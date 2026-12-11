# Tessera: Eufy motion alert with snapshot

When a Eufy camera sees motion, your [Tessera](https://github.com/MaxGramser/homeassistant_espscreen) screen wakes up
and shows the camera's snapshot. Quiet hours keep it dark at night. Two ways to install it; pick one.

## Option 1: Tessera plugin (Add with a link)

In Tessera, open **Plugins**, press **Add with a link** and paste:

```
https://github.com/FORCEGC/tessera-eufy-motion-alert/tree/main/eufy_motion
```

Setup steps and settings: [eufy_motion/README.md](eufy_motion/README.md). It builds into the screen's firmware, has
its own camera tile, and its quiet hours and switches live on the screen.

## Option 2: Home Assistant blueprint

No firmware build; uses Tessera's built-in alert card. Several cameras, every screen, per-day quiet hours.

[![Open your Home Assistant instance and show the blueprint import dialog with this blueprint pre-filled.](https://my.home-assistant.io/badges/blueprint_import.svg)](https://my.home-assistant.io/redirect/blueprint_import/?blueprint_url=https%3A%2F%2Fgithub.com%2FFORCEGC%2Ftessera-eufy-motion-alert%2Fblob%2Fmain%2Fblueprints%2Fautomation%2Ftessera_eufy_motion_alert.yaml)

The rest of this page is about the blueprint.

## What it does

- Wakes every Tessera screen (or just the ones you name) when a detection sensor turns on.
- Shows Tessera's alert card with the camera's picture at that moment: Eufy's camera entity shows the snapshot of the
  last event, so you see the car or person that set it off.
- Sets the title and icon from what was detected: **Person at Driveway** with a person icon, **Vehicle at Front Door** with
  a car, **Motion at Backyard** otherwise.
- Skips the alert during quiet hours (they can cross midnight, such as 22:00 to 07:00) and on the days you pick.
- Optionally mutes itself while a switch or helper of your choice is on (a "Camera alerts off" toggle, guest mode).
- Has a cooldown, so one visitor gives one alert instead of ten.

## You need

- Home Assistant with the [Eufy Security integration](https://github.com/fuatakgun/eufy_security) (and its
  `eufy-security-ws` add-on) set up. **Your Eufy login goes there, not here.** This blueprint only uses the camera and
  sensor entities that integration makes, so it never sees your password and anyone can use it with their own account.
- The Tessera app (ESP Screen Manager) in Home Assistant, version 0.2.133 or newer to pick screens by name.
- Tessera screens on firmware 0.2.57 or newer for the picture. The 2.8-inch CYD shows the alert without the picture.

It also works with cameras from other brands: any camera entity plus a motion binary sensor.

## Set up

1. Press the **Import Blueprint** button above, or in Home Assistant go to **Settings > Automations & scenes >
   Blueprints > Import blueprint** and paste:
   `https://github.com/FORCEGC/tessera-eufy-motion-alert/blob/main/blueprints/automation/tessera_eufy_motion_alert.yaml`
2. Open the blueprint and press **Create automation**.
3. Under **Camera**, pick the camera's detection sensors (for example *Driveway Motion detected* and *Driveway Person
   detected*) and the camera itself (*camera.driveway*).
4. Under **Quiet hours**, set when the screen should stay dark.
5. Under **On the screen**, leave **Screens** empty for every screen, or type a screen's name (`kitchen-screen`) or a
   room. Separate several with commas.
6. Save. Walk in front of the camera to try it.

Make one automation per camera.

## Tips

- **The alert shows the previous picture.** Eufy uploads the new snapshot a few seconds after the motion event. Raise
  **Wait for the snapshot** to 5 or 8 seconds.
- **Too many alerts.** Pick only the *Person detected* sensor, or raise the **Cooldown**.
- **Quiet hours across midnight** follow the day they started on in the clock's sense: with 22:00 to 07:00 and only
  Saturday ticked, Saturday 23:00 is quiet but Sunday 01:00 is not.
- **Battery cameras** (eufyCam, Video Doorbell battery) don't stream all the time, so opening the live view after a tap
  may take a moment.
- **Want to mute it from the screen?** Make an `input_boolean` called "Camera alerts off", put it under **Pause while on**,
  and add it to your Tessera layout as a tile.

## How it works

The automation fires Tessera's `esp_screens_show_alert` event with the camera entity in its `camera` field. The Tessera
app turns that into the alert card and sends the camera's picture to each screen that can show it. Nothing is installed
on the screen and no firmware rebuild is needed.

## License

MIT
