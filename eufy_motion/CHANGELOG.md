# Changelog

## 0.2.1 - 2026-12-11
- "Eufy motion status" also says when the snapshot card is drawn, when it closes and after how long, and when the
  screen goes to standby or Tessera closes the cards: to see what takes a snapshot away.

## 0.2.0 - 2026-12-11
- Motion is taken the moment the sensor turns on (its on_press), not by comparing states every quarter second.
- New in Home Assistant: "Eufy motion status" says what the plugin did with the last motion (shown, or why it was
  skipped), and the "Eufy test alert" button shows the alert now, to try it out.

## 0.1.0 - 2026-12-11
- First version: motion wakes the screen and shows the Eufy camera's snapshot, with quiet hours, how long it shows
  and a wait for the snapshot as settings.
- A tile with the camera's latest snapshot and when it last saw motion.
