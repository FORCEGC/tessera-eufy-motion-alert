# Eufy motion

> Turn on **Motion alerts** in the plugin's settings after adding it, and put the **Eufy camera** tile on any page:
> the screen shows a camera's snapshot only for a camera that is on its layout.

When your Eufy camera sees motion, the screen wakes up and shows the camera's snapshot over the whole width of the
glass: the car or person that set it off. Quiet hours keep the screen dark at night. A tile shows the camera's latest
snapshot and when it last saw motion.

It works with any camera in Home Assistant that has a motion sensor, not only Eufy.

## You need

- Home Assistant with the [Eufy Security integration](https://github.com/fuatakgun/eufy_security). **Your Eufy login
  goes there.** The plugin only reads the camera and the motion sensor that integration makes; it never sees your
  password.
- A Tessera screen that shows pictures (not the CYD, the Waveshare 3.5-inch or the Hosyond 4-inch).
- The screen allowed to read Home Assistant's entities (Tessera asks this when the plugin is added).

## Set up

1. In Tessera, open **Plugins**, press **Add with a link** and paste
   `https://github.com/FORCEGC/tessera-eufy-motion-alert/tree/main/eufy_motion`.
2. Add it to a screen. Choose the **Camera** (such as `camera.driveway`) and the **Motion sensor** (such as
   `binary_sensor.driveway_motion_detected`, or `..._person_detected` for people only). The screen builds.
3. In **Layout**, put the **Eufy camera** tile for that camera on any page (page 2 is fine).
4. In the screen's **Plugins** tab, open Eufy motion, and under **Settings** turn on **Motion alerts**. Set **Quiet
   from** and **Quiet until** (hours, 0 to 23; 22 to 7 is 10 PM to 7 AM).
5. Press **Eufy test alert** (the screen's device in Home Assistant) or walk in front of the camera.
   **Eufy motion status** on the same device says what happened with the last motion.

The same settings are on the screen itself: hold the top bar, then Settings, Plugins, Eufy motion.

## Settings

| Setting | Default | What |
|---|---|---|
| Motion alerts | Off | Wake the screen and show the snapshot on motion. |
| Quiet hours | On | No alerts between Quiet from and Quiet until. |
| Quiet from | 22 | The hour the quiet starts. |
| Quiet until | 7 | The hour it ends; earlier than Quiet from means past midnight. |
| Show snapshot for | 60 s | Then the snapshot closes by itself. A tap closes it at once. |
| Wait for snapshot | 3 s | Eufy uploads the new picture a few seconds after the motion. Raise it if you see the previous one. |

Motion within 30 seconds of an alert gives no second alert, so one visitor is one alert.

## Good to know

- One camera per screen. For both motion and person sensors of a camera, make a group helper in Home Assistant
  (Settings, Devices & services, Helpers, Group, Binary sensor group) and choose the group as the motion sensor.
- Battery cameras send a new snapshot only when they record an event; the snapshot is the event's picture, not a live view.
- Without a Tessera plugin, the Home Assistant blueprint in this repository does the same with Tessera's alert card.

## Privacy

Nothing leaves your home through this plugin: the screen reads the motion sensor and the camera's name from Home
Assistant, and Tessera's app gets the camera's picture from Home Assistant, as for its own camera tiles.
