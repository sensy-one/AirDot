<a href="https://sensy-one.com/products/airdot-white"><picture><source media="(prefers-color-scheme: dark)" srcset=".github/logo-dark.svg"><img alt="Sensy-One" src=".github/logo-light.svg" height="40"></picture></a>

# AirDot

[![Firmware](https://img.shields.io/github/v/release/sensy-one/AirDot?style=for-the-badge&label=firmware&color=2EA44F)](https://github.com/sensy-one/AirDot/releases/latest) [![Home Assistant](https://img.shields.io/badge/Home%20Assistant-ESPHome%20%7C%20MQTT-18BCF2?style=for-the-badge&logo=homeassistant&logoColor=white)](#get-started) [![Homey Pro](https://img.shields.io/badge/Homey%20Pro-app-7B61FF?style=for-the-badge)](https://homey.app/a/com.sensy-one/) [![Discord](https://img.shields.io/badge/dynamic/json?url=https%3A%2F%2Fdiscord.com%2Fapi%2Fv9%2Finvites%2FTB78Wprn66%3Fwith_counts%3Dtrue&query=%24.approximate_member_count&suffix=%20members&label=Discord&logo=discord&logoColor=white&color=5865F2&style=for-the-badge)](https://discord.com/invite/TB78Wprn66)

## Welcome

<p align="center"><img src="https://sensy-one.com/cdn/shop/files/airdot-white-home-overview.png?width=600" alt="AirDot" width="220"></p>

AirDot shows the air in your room on a round colour display: one clear status, what to do about it, and a history page for every measurement. It works on its own without Wi-Fi, or connects locally to Home Assistant and Homey Pro, or to your own MQTT broker, with no cloud account. It comes in black and white, and both run the same firmware.

This repository holds the firmware and the setup guide. For specifications, see the product page for the [AirDot (Black)](https://sensy-one.com/products/airdot) or the [AirDot (White)](https://sensy-one.com/products/airdot-white).

## Get started

### What you need

- AirDot and the included USB-C cable.
- A 5 V USB-C power supply.
- A 2.4 GHz Wi-Fi network, if you want to connect AirDot. 5 GHz networks are not supported. AirDot also works without Wi-Fi.
- A phone, tablet or computer with a web browser.
- One or more of these:
  - Home Assistant with the ESPHome integration.
  - Homey Pro with the [SENSY-ONE app](https://homey.app/a/com.sensy-one/).
  - An MQTT broker.
- AirDot and your Home Assistant or Homey Pro on the same local network.

### 1. Power on

1. Connect AirDot to the 5 V USB-C power supply with the included cable.
2. Wait until the display shows **Choose language**.
3. Short-press the action button to move to the next language.
4. Hold the action button to confirm your choice.
5. The display shows **Set up AirDot** with the name of its setup network. Leave the button alone now: holding it on this screen selects **Later** and closes the setup network. If it happens, hold the button again to reopen setup.

### 2. Connect to your network

1. On your phone, tablet or computer, open the Wi-Fi settings and join the network shown on the display. It is called `airdot-` followed by six characters from its MAC address, for example `airdot-a1b2c3`. It has no password.
2. Open `http://192.168.4.1` in your browser. The **Set up AirDot** page opens.
3. Under **Connection**, select your 2.4 GHz network from **Wi-Fi network** and enter the **Wi-Fi password**. If you do not want to use Wi-Fi, select **Continue without Wi-Fi** instead.
4. Under **Integrations**, turn on what you want to use. [Step 3](#3-add-to-home-assistant), [step 4](#4-add-to-homey-pro) and **Optional: Connect to MQTT** under [Optional steps](#optional-steps) explain each option. You can also come back to this later.
5. Check the other sections, such as **Time**, **Location** and **Alerts**. You can leave them at their defaults.
6. Select **Save** from a device that uses your local time zone. AirDot takes its time zone, including daylight saving time, from the browser you save with.
7. AirDot shows **Connecting** while it tests your Wi-Fi details, for up to 60 seconds. When it works, the display shows **AirDot is set up** and then opens the overview. If the connection fails, AirDot goes back to the setup screen so you can correct the network or password.

To change settings later, hold the action button for about 1 second. When AirDot is on your Wi-Fi, the display shows **Open AirDot setup in your browser:** with a local address, for example `http://192.168.1.42`. Open that address on a phone, tablet or computer on your network. Without Wi-Fi, AirDot starts the `airdot-` setup network again and you use `http://192.168.4.1`. After first-time setup, the setup page closes on its own after 10 minutes without activity.

### 3. Add to Home Assistant

Do not combine this step with MQTT discovery (**Optional: Connect to MQTT** under [Optional steps](#optional-steps)), or AirDot shows up twice.

1. Open AirDot setup: hold the action button for about 1 second and open the address shown on the display. Turn on **Home Assistant & Homey Pro** under **Integrations** and select **Save**. This option is off by default, and Home Assistant cannot find AirDot until you turn it on.
2. In Home Assistant, go to **Settings > Devices & services**.
3. Under **Discovered**, find AirDot as an ESPHome device and select **Add**.
4. Confirm. Home Assistant does not ask for an encryption key, because the firmware does not use one.
5. AirDot shows up as a device with its measurements, display controls and a **Firmware Update** entity. Setup is complete.

If AirDot is not discovered, select **Add integration**, choose **ESPHome** and enter the IP address that AirDot shows when you open setup.

Your automations can also send messages and camera snapshots to the display through the ESPHome actions `show_display_alert` and `show_snapshot_alert`.

### 4. Add to Homey Pro

1. Install the [SENSY-ONE app](https://homey.app/a/com.sensy-one/) on your Homey Pro.
2. Make sure AirDot and Homey Pro are on the same local network.
3. Open AirDot setup: hold the action button for about 1 second and open the address shown on the display. Turn on **Home Assistant & Homey Pro** under **Integrations** and select **Save**. You do not need Home Assistant for this.
4. In the Homey app, go to **Devices**, select **+** and choose **SENSY-ONE**, then **AirDot**.
5. Select your sensor in the list and finish pairing.
6. The measurements appear in Homey. Setup is complete.

You can now use them in Flows and Insights. Flows can also show messages and camera snapshots on AirDot.

### Optional steps

<details>
<summary>Optional: Read sensor values with the local API</summary>

In AirDot setup, turn on **Local API** under **Integrations** and select **Save**.

Open the link shown below the switch or send an HTTP GET request to `http://192.168.1.42:8080/api/v1/sensors`. Replace `192.168.1.42` with your AirDot’s IP address.

```json
{
  "sensors": {
    "co2_ppm": 746,
    "temperature_c": 19.81,
    "humidity_pct": 49.43,
    "pressure_hpa": 1033.611,
    "illuminance_lx": 0,
    "pm1_ug_m3": 1.2,
    "pm2_5_ug_m3": 1.4,
    "pm4_ug_m3": 1.5,
    "pm10_ug_m3": 1.6,
    "voc_index": 90,
    "nox_index": 1
  }
}
```

</details>

<details>
<summary>Optional: Connect to MQTT</summary>

Only if you use your own MQTT broker.

If you already added AirDot in Home Assistant in [step 3](#3-add-to-home-assistant), do not also use MQTT discovery, or AirDot shows up twice.

MQTT works on its own and does not need the **Home Assistant & Homey Pro** option.

1. Open AirDot setup: hold the action button for about 1 second and open the address shown on the display. Turn on **MQTT** under **Integrations**.
2. Enter the **Server**: the IP address or host name of your broker.
3. Enter the **Port**. The default is `1883`.
4. Enter a **Username** and **Password** if your broker needs them.
5. If you want, enter a **Topic prefix**. If you leave it at the default `airdot`, AirDot uses its device name, for example `airdot-a1b2c3`, so several AirDots can share a broker without changes. If you type your own prefix, give each AirDot a different one.
6. Select **Save**.

AirDot publishes on the standard ESPHome topics, `<prefix>/<component>/<name>/state`, for example `airdot-a1b2c3/sensor/co2/state`, and listens for commands on `.../command`. The prefix is the device name unless you set your own. Home Assistant MQTT discovery is on, so Home Assistant with the MQTT integration picks AirDot up automatically.

</details>

## Firmware updates

> [!WARNING]
> Keep the AirDot powered until it has restarted on the new firmware.

New firmware is published on the [Releases page](https://github.com/sensy-one/AirDot/releases).

### Update in Home Assistant

AirDot checks GitHub for a new release every 6 hours, so it needs internet access.

1. When an update is available, Home Assistant shows it under **Settings > Updates** and on the device page as **Firmware Update**.
2. Select the update and then **Install**. Nothing is installed until you do.
3. Wait until AirDot restarts. **Firmware Update** on the device page now shows the new version. The screen turns off during the update.

### Other ways to update

<details>
<summary>Optional: Update by hand from the setup page</summary>

1. Read the release notes and download the file ending in `.firmware.ota.bin` from the [latest release](https://github.com/sensy-one/AirDot/releases/latest).
2. Open AirDot setup: hold the action button for about 1 second and open the address shown on the display. Without Wi-Fi, join the `airdot-` network and open `http://192.168.4.1` in your browser.
3. Under **Firmware update**, select **Choose firmware file** and choose the `.firmware.ota.bin` file.
4. Select **Update firmware**.
5. Wait until the page shows **Update successful** and AirDot restarts.

</details>

<details>
<summary>Optional: Recover or update over USB</summary>

Use this if AirDot no longer starts or cannot be reached over Wi-Fi.

1. Download the file ending in `.firmware.factory.bin` from the [latest release](https://github.com/sensy-one/AirDot/releases/latest).
2. Connect AirDot to your computer with a USB-C data cable. Some cables only charge.
3. Open [ESPHome Web](https://web.esphome.io/) in Chrome or Edge, select **Connect** and choose the serial port of AirDot.
4. Select **Install**, choose the `.firmware.factory.bin` file and wait until it finishes.
5. Disconnect the USB-C data cable and connect AirDot to its 5 V USB-C power supply again. If AirDot starts at **Choose language**, follow [Get started](#get-started) again from step 1.

You do not need an ESPHome setup for this. ESPHome Web is only used to write the file.

</details>

---

Questions or ideas? Join the community on Discord or open an [issue](../../issues).

[![Join our Discord](https://img.shields.io/badge/dynamic/json?url=https%3A%2F%2Fdiscord.com%2Fapi%2Fv9%2Finvites%2FTB78Wprn66%3Fwith_counts%3Dtrue&query=%24.approximate_member_count&suffix=%20members&label=Join%20our%20Discord&logo=discord&logoColor=white&color=5865F2&style=for-the-badge)](https://discord.com/invite/TB78Wprn66)

[sensy-one.com](https://sensy-one.com) · [Licence](LICENSE.txt)
