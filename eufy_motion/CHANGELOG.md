# Changelog

## 0.2.0 - 2026-12-11
- Motion is taken the moment the sensor turns on (its on_press), not by comparing states every quarter second.
- New in Home Assistant: "Eufy motion status" says what the plugin did with the last motion (shown, or why it was
  skipped), and the "Eufy test alert" button shows the alert now, to try it out.

## 0.1.0 - 2026-12-11
- First version: motion wakes the screen and shows the Eufy camera's snapshot, with quiet hours, how long it shows
  and a wait for the snapshot as settings.
- A tile with the camera's latest snapshot and when it last saw motion.
