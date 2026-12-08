<a id="readme-top"></a>


<br />
<div align="center">
  <a>
    <img src="images/icon.png" alt="Logo" width="180" height="180" style="border-radius: 50%" >
  </a>

  <h3 align="center">SensorSPHERE Unit</h3>

  <p align="center">
    This repository contains the source code necessary for setting up and managing the M5Stack devices, including firmware development using PlatformIO and C++.
    <br /><br />
    <!-- Add documentation folder for Unit -->
    <!-- <a href="https://github.com/Maintenance-Lab/SensorSPHEREUnit/tree/development/docs">View Documentation</a>
    &middot; -->
    <a href="https://github.com/Maintenance-Lab/SensorSPHEREGateway">Reference SensorSPHERE Gateway</a>
    &middot;
    <a href="https://github.com/Maintenance-Lab/SensorSPHEREPortal">Reference SensorSPHERE Portal</a>
  </p>

[![Cpp][Cpp]][Cpp-url] [![MQTT][MQTT]][MQTT-url]

</div>

<details>
  <summary>Table of Contents</summary>
  <ol>
    <li>
      <a href="#about-the-unit">About the Unit</a>
      </ul>
    </li>
    <li>
      <a href="#getting-started">Getting Started</a>
      <ul>
        <li><a href="#Dependencies">Dependencies</a></li>
        <li><a href="#installation">Installation, compilation and uploading</a></li>
        <li><a href="#configuration">Running</a></li>
      </ul>
    </li>
    <li><a href="#future-features">Future Features</a></li>
    <li><a href="#license">License</a></li>
  </ol>
</details>

# About the Unit
Welcome to the **SensorSPHEREUnit** repository, a core component of the SensorSPHERE project, which aims to improve how companies and students interact with real-time sensor data. The SensorSPHERE project facilitates seamless integration of microcontroller devices equipped with various sensors, enabling users to conduct experiments and access sensor data through a dedicated web environment.

The SensorSPHEREUnit is responsible for the direct interaction with the hardware - specifically, M5Stack devices equipped with sensors. It uses MQTT for communication, allowing devices to connect to a broker and recieve data from and transmit data back to the server during experiments. This repository contains the source code necessary for setting up and managing the M5Stack devices, including firmware development using PlatformIO and C++.

The Unit is the component of the system that actively collects the data and sends it to the Gateway. The instructions for each measurement are send to the Unit by the Portal via the Gateway. With these instructions a custom measuring frequency can be set and for each measurement session different sensors can be enabaled and disabled. Via the same route 

To get a better overview of the complete system and how the SensorSPHERE Unit fits within that system **please refer to our dedicated documentation page:** <a href="https://github.com/Maintenance-Lab/SensorSPHEREDocs"><strong>Explore the docs »</strong></a>

_Note: The current structure and features reflect an ongoing development process, and some components may not yet represent the final implementation._

# Getting Started
This section describes how to set up the project so it can be built and run successfully.

## Dependencies
The library dependencies against which the project was last verified are:
* I2C MPU6886 IMU @ 1.0.0
* I2C AXP192 Power management @ 1.0.4
* M5Core2 @ 0.1.9
* ClosedCube TCA9548A @ 2020.5.21
* ClosedCube I2C Driver @ 2020.9.8
* PubSubClient @ 2.8.0
* Arduino_BMI270_BMM150 @ 1.2.1
* SparkFun BMI270 Arduino Library @ 1.0.3
* ArduinoJson @ 7.4.2
* VL53L0X @ 1.3.1
* WiFiManager @ 2.0.17
* Wire @ 2.0.0
* SPI @ 2.0.0
* FS @ 2.0.0
* SD @ 2.0.0
* SPIFFS @ 2.0.0
* WiFi @ 2.0.0
* Update @ 2.0.0
* WebServer @ 2.0.0
* DNSServer @ 2.0.0

<p align="right">(<a href="#readme-top">back to top</a>)</p>

## Installation, compilation and uploading
The following steps describe how to install the SensorSPHERE unit on an M5Stack Core 2 device. It is assumed that the repository has already been cloned and that an M5Stack Core 2 device is already connected via a COM port.

1. Install PlatformIO (VS Code recommended), use the <a href="https://docs.platformio.org/en/latest/integration/ide/pioide.html"><strong>PlatformIO IDE VS Code extension</strong></a> (our preferred option) or <a href="https://docs.platformio.org/en/latest/core/index.html"><strong>PlatformIO Core</strong></a>.
2. Install the required libraries. Ensure that all necessary libraries are installed as predefined in the `platformio.ini` file and as described in the dependencies section of this README. If any version conflicts occur, you may downgrade to the versions listed in the dependency list that were used during development.
3. Upload the project to the device/microcontroller (in our case, the M5Stack Core 2) using the right arrow in PlatformIO(->).

<p align="right">(<a href="#readme-top">back to top</a>)</p>

## Running
Once the previous steps have been successful, the unit can be used in the following way. Assuming you've already compiled and uploaded the code to the device.

At startup the Core2 presents three operating modes:

| Touch option | Mode | Behavior |
| ------ | ---- | -------- |
| Online | SensorSPHERE | Uses the existing Wi-Fi, MQTT, Gateway, and Portal workflow. |
| Demo | Demo | Discovers sensors, including the built-in microphone, and provides live values, a rolling 10-second graph, and a 3D tilt view without storing or publishing measurements. Use the on-screen view tabs plus Sensor, Pause, and Menu controls. |
| Field | Field Logger | Measures without a network and saves sessions to the microSD card. Use the on-screen controls to select a rate, start or stop, and add markers. |

The mode menu is shown after every boot. SensorSPHERE connection and idle screens provide a `C` button route back to the menu; reboot to leave the mode while an online measurement is controlled by the Portal.

Field Logger requires a FAT32 microSD card. Tap the sensor name to select one detected sensor and tap the rate to choose 1, 5, 10, 20, 50, or 100 Hz. Each session is stored as `/dataN.csv`, a plain comma-separated table with one row per sample, for example:

```csv
time_s,acceleration_x_g,acceleration_y_g,acceleration_z_g,gyroscope_x_dps,gyroscope_y_dps,gyroscope_z_dps,tmp,marker
0.010,0.012,-0.004,1.002,0.31,-0.12,0.06,31.2,
0.020,0.011,-0.003,1.001,0.30,-0.10,0.07,31.2,1
```

`time_s` is the time since START in seconds. Each active channel gets its own column, named after the measurement and its unit. Tapping MARK puts a running marker number (1, 2, 3, …) in the `marker` column of the next sample. Numbers use a dot as decimal separator; in Excel with a comma-decimal locale, import the file via Data → From Text/CSV. Stop the session from the screen before removing the card so the final batch is flushed.

The displayed sample rate is the requested acquisition rate for the selected sensor. Actual maximum throughput depends on the attached sensor and SD-card write latency.

The built-in microphone reports estimated RMS and peak sound levels in dB SPL using 44.1 kHz audio and the SPM1423 nominal sensitivity of approximately `-26 dBFS at 94 dB SPL`. The result is useful for workshop comparisons, but it is unweighted and individual devices require calibration against a sound-level meter for measurement-grade accuracy. Its maximum field-logging rate is 20 Hz so each reading has a stable audio window.

The ENV III unit (SHT30 + QMP6988, connected directly to Port A) logs temperature (`temp`, °C), relative humidity (`hum`, %RH) and barometric pressure (`pres`, hPa). Every record holds a fresh measurement of all three values. The maximum field-logging rate is 5 Hz, because faster sampling self-heats the SHT30 and skews the temperature. During an online measurement at a higher session rate (for example together with an IMU), the ENV III keeps sampling at 5 Hz while the other sensors run at the session rate; every record carries its own `t` timestamp.

#### ENV III in Field Logger

Temperature and humidity respond over seconds, so consecutive 5 Hz samples are nearly identical; their value is in averaging out sensor noise. An ENV III field session therefore writes two averaged tables instead of one row per sample:

`/dataN.csv`: one row per second with the mean of that second's samples.

```csv
time_s,temperature_C,humidity_%RH,pressure_hPa,samples,marker
1,23.31,29.42,1019.41,5,
2,23.31,29.45,1019.40,5,1
```

`/dataN_min.csv`: one row per minute, the table to use for analysis.

```csv
time_s,temperature_C,temperature_min_C,temperature_max_C,humidity_%RH,pressure_hPa,dew_point_C,absolute_humidity_g/m3,pressure_trend_hPa/3h,samples,marker
60,23.31,23.27,23.36,29.44,1019.40,4.48,6.16,,300,1
```

- `time_s` is the end of the averaging window, in seconds since START.
- Temperature min/max are taken over the raw samples, to show short fluctuations.
- Dew point (Magnus formula, relevant for condensation and mould risk) and absolute humidity (relevant for ventilation and moisture balance) are computed from the minute means.
- `pressure_trend_hPa/3h` is a least-squares fit over the minute-mean pressures of the last 3 hours, expressed as hPa per 3 hours (the usual window for weather tendency). It stays empty for the first 30 minutes and is scaled to 3 hours until 3 hours of data exist.
- `samples` is the number of readings in the row: 5 per second at 5 Hz, 300 per minute. A lower number means a partial window (the last row before STOP) or a failed read.
- MARK puts the marker number in the row of the second and minute in which it was pressed.

The on-screen record count shows the number of 1-second rows.

The ENV III should hang on its Grove cable away from the Core2: the Core2 warms up while running and writing to the SD card, which adds a small, load-dependent positive offset to the temperature. If accuracy matters, compare against a reference thermometer for a while and correct for the offset afterwards.

Online measurement state, sample rate, and enabled sensor channels are stored in ESP32 non-volatile storage. If the unit restarts unexpectedly during an online measurement, it bypasses the mode menu, reconnects, restores the configuration, and resumes measuring. A normal Portal stop command or manually returning to the mode menu clears this recovery state.

1. Ensure that the <a href="https://github.com/Maintenance-Lab/SensorSPHEREGateway">SensorSPHERE Gateway</a> and the <a href="https://github.com/Maintenance-Lab/SensorSPHEREPortal">SensorSPHERE Portal</a> are running.
2. Power on the physical device (in this case, an M5Stack Core 2).
3. The device will show its mac address which will be used in the following step.
4. Using a separate device (such as a smartphone), connect to the Wi-Fi hotspot hosted by the unit with its SSID being its own mac address.
5. Once connected to the unit, a window will open, showing you possible networks to connect to in the nearby area. Select the gateway Wi-Fi network with the password you've configured on the Gateway itself. After completing this step, you've succesfully connected the Unit device to the gateway.
6. The unit is now fully configured and operates automatically. You can leave the unit running and send instructions by starting a measurement session in the Portal.

_Note: Once you've connected the Unit to the Gateway system, this will be saved for future uses. After configuration, the unit will automatically reconnect to the gateway and portal unless the unit is reset._


<p align="right">(<a href="#readme-top">back to top</a>)</p>

# Key Features

- **MQTT protocol support**: Efficient messaging between Unit and Gateway systems.
- **Custom protocol**: Ensures clear expectations through a custom MQTT-based protocol, tailor-made for a sensor system that gathers continuous data.
- **Flexible sensor integration**: Supports a wide range of sensors, making it ideal for experimental setups that require a diverse sensor selection.
- **Modular design**: Enables easy addition of new sensors for a future-proof architecture. The design structure is easy to maintain, as microcontroller logic and sensor module logic can be developed separately and plugged in whenever needed.
- **Comprehensive configuration support**: Based on the configuration defined by the portal system, the Unit is responsible for applying and running the specified settings.
With high customizability, the system can be fine-tuned to conserve valuable resources. For example, only the accelerometer of an IMU (Inertial Measurement Unit) can be enabled while excluding gyroscope and temperature data. This significantly reduces payload size and improves resource efficiency.
- **Real-time data pipeline with phased responsibilities**: The Unit is solely responsible for sending data as efficiently as possible, while other systems handle data extraction, aggregation, and scheduling. A clear listen-and-command structure allows the system to operate in different phases, each designed to maximize resource efficiency.
- **One-time setup with automatic startup**: Once configured, no further physical interaction with the Unit systems is required. All configurations and settings are managed centrally through the portal system. While manual startup sequences are typically time-intensive, this approach eliminates that overhead.

<p align="right">(<a href="#readme-top">back to top</a>)</p>

# Communication Protocol

The Unit talks to the rest of the SensorSPHERE system over **MQTT** (port 1883). It connects to the broker running on the Gateway and uses the gateway IP as the broker address. Every Unit logs in with its **own MQTT credentials** (username `unit-<mac>`), which are entered once in the WiFi setup portal and stored in NVS. No credentials are hardcoded in the firmware. See [docs/mqtt-credentials.md](docs/mqtt-credentials.md). All topics use the device MAC address as returned by the ESP32 (uppercase, e.g. `A0:4E:37:XX:XX:XX`).

## Published topics

| Topic | Payload | When |
| ----- | ------- | ---- |
| `op/<MAC>/handshake/hello` | `mac`, `firmware`, `manufacturer`, `model`, `batteryLevel`, `chargingStatus`, `sensorModules[]` (each with `manufacturer`, `moduleName`, `sensors[].measurements[]` incl. `type`, `alias`, `unit`, `accuracy`, `minRange`, `maxRange`, `active`) | On startup (handshake), retried on timeout |
| `op/<MAC>/heartbeat` | `mac`, `firmware`, `uptime`, `batteryLevel`, `chargingStatus`, `ipAddress`, `status` | Every 30 seconds while idle |
| `op/<MAC>/validateConfigurationResult` | `mac`, `sampleRate` | After the dry-run configuration test |
| `data/<MAC>/sendBatch` | `{ "mac": ..., "data": [ measurement, ... ] }` | Measurement batches (max batch size 12) |

## Subscribed topics

| Topic | Payload | Effect |
| ----- | ------- | ------ |
| `op/<MAC>/handshake/ack` | `{ "status": "idle" \| "measuring" }` | Confirms the handshake and sets the starting state |
| `op/<MAC>/validateConfiguration` | `{ "configurationSettings": [ ... ] }` | Applies the sensor configuration and runs a 5 second dry-run test, then reports the achieved sample rate |
| `op/<MAC>/start` | `{ "sampleRate": ... }` | Starts measuring (only if configuration was validated) |
| `op/<MAC>/stop` | — | Stops measuring and returns to idle |

## States

The firmware runs a small state machine: `Handshake` -> `Idle` -> `ConfigTest` -> `Measuring`, controlled by the messages above. After the one-time WiFi setup (via the unit's own access point), the unit reconnects to the Gateway automatically.

<p align="right">(<a href="#readme-top">back to top</a>)</p>

# Future Features

See the [open issues](https://github.com/Maintenance-Lab/SensorSPHEREUnit/issues) for a full list of proposed features (and known issues).

<p align="right">(<a href="#readme-top">back to top</a>)</p>


# License
This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

<p align="right">(<a href="#readme-top">back to top</a>)</p>


<!-- MARKDOWN LINKS & IMAGES -->
[Cpp]: https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white
[Cpp-url]: https://cplusplus.com
[Sequelize]: https://img.shields.io/badge/Sequelize-52B0E7?style=for-the-badge&logo=sequelize&logoColor=white
[Sequelize-url]: https://sequelize.org/
[SQLite]: https://img.shields.io/badge/SQLite-07405E?style=for-the-badge&logo=sqlite&logoColor=white
[SQLite-url]: https://www.sqlite.org/
[MQTT]: https://img.shields.io/badge/MQTT-FF6C37?style=for-the-badge&logo=mqtt&logoColor=white
[MQTT-url]: http://mqtt.org/

[contributors-shield]: https://img.shields.io/github/contributors/Maintenance-Lab/SensorSPHEREUnit.svg?style=for-the-badge
[contributors-url]: https://github.com/Maintenance-Lab/SensorSPHEREUnit/graphs/contributors
[issues-shield]: https://img.shields.io/github/issues/Maintenance-Lab/SensorSPHEREUnit/.svg?style=for-the-badge
[issues-url]: https://github.com/Maintenance-Lab/SensorSPHEREUnit/issues
[license-shield]: https://img.shields.io/badge/License-MIT-yellow.svg?style=for-the-badge
[license-url]: https://github.com/Maintenance-Lab/SensorSPHEREUnit/blob/development/LICENSE
