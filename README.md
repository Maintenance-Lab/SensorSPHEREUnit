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
    <a href="https://github.com/Maintenance-Lab/SensorSPHEREPortal/tree/development/docs">View Documentation</a>
    &middot;
    <a href="https://github.com/Maintenance-Lab/SensorSPHEREGateway">Reference SensorSPHERE Gateway</a>
    &middot;
    <a href="https://github.com/Maintenance-Lab/SensorSPHEREPortal">Reference SensorSPHERE Portal</a>
  </p>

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

# Future Features

See the [open issues](https://github.com/Maintenance-Lab/SensorSPHEREUnit/issues) for a full list of proposed features (and known issues).

<p align="right">(<a href="#readme-top">back to top</a>)</p>


# License
This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

<p align="right">(<a href="#readme-top">back to top</a>)</p>



[Cplusplus]: https://img.shields.io/badge/c++-%2300599C.svg?style=for-the-badge&logo=c%2B%2B&logoColor=white
[React.js]: https://img.shields.io/badge/React-20232A?style=for-the-badge&logo=react&logoColor=61DAFB
[React-url]: https://reactjs.org/
[Next.js]: https://img.shields.io/badge/Next.js-000000?style=for-the-badge&logo=nextdotjs&logoColor=white
[Next-url]: https://nextjs.org/
[Mui]: https://img.shields.io/badge/Material--UI-007FFF?style=for-the-badge&logo=mui&logoColor=white
[Mui-url]: https://mui.com/
[TypeScript]: https://img.shields.io/badge/TypeScript-3178C6?style=for-the-badge&logo=typescript&logoColor=white
[TypeScript-url]: https://www.typescriptlang.org/
[Node.js]: https://img.shields.io/badge/Node.js-339933?style=for-the-badge&logo=node.js&logoColor=white
[Node-url]: https://nodejs.org/
[Express]: https://img.shields.io/badge/Express-000000?style=for-the-badge&logo=express&logoColor=white
[Express-url]: https://expressjs.com/
[Sequelize]: https://img.shields.io/badge/Sequelize-52B0E7?style=for-the-badge&logo=sequelize&logoColor=white
[Sequelize-url]: https://sequelize.org/
[SQLite]: https://img.shields.io/badge/SQLite-07405E?style=for-the-badge&logo=sqlite&logoColor=white
[SQLite-url]: https://www.sqlite.org/
[MQTT]: https://img.shields.io/badge/MQTT-FF6C37?style=for-the-badge&logo=mqtt&logoColor=white
[MQTT-url]: http://mqtt.org/



<!-- MARKDOWN LINKS & IMAGES -->
<!-- https://www.markdownguide.org/basic-syntax/#reference-style-links -->
[contributors-shield]: https://img.shields.io/github/contributors/Maintenance-Lab/SensorSPHEREPortal.svg?style=for-the-badge
[contributors-url]: https://github.com/Maintenance-Lab/SensorSPHEREPortal/graphs/contributors
[forks-shield]: https://img.shields.io/github/forks/othneildrew/Best-README-Template.svg?style=for-the-badge
[forks-url]: https://github.com/othneildrew/Best-README-Template/network/members
[stars-shield]: https://img.shields.io/github/stars/othneildrew/Best-README-Template.svg?style=for-the-badge
[stars-url]: https://github.com/othneildrew/Best-README-Template/stargazers
[issues-shield]: https://img.shields.io/github/issues/Maintenance-Lab/SensorSPHEREPortal/.svg?style=for-the-badge
[issues-url]: https://github.com/Maintenance-Lab/SensorSPHEREPortal/issues
[license-shield]: https://img.shields.io/badge/License-MIT-yellow.svg?style=for-the-badge
[license-url]: https://github.com/Maintenance-Lab/SensorSPHEREPortal/blob/development/LICENSE
[linkedin-shield]: https://img.shields.io/badge/-LinkedIn-black.svg?style=for-the-badge&logo=linkedin&colorB=555
[linkedin-url]: https://linkedin.com/in/othneildrew
[product-screenshot]: images/screenshot.png
[Next.js]: https://img.shields.io/badge/next.js-000000?style=for-the-badge&logo=nextdotjs&logoColor=white
[Next-url]: https://nextjs.org/
[React.js]: https://img.shields.io/badge/React-20232A?style=for-the-badge&logo=react&logoColor=61DAFB
[React-url]: https://reactjs.org/
[Vue.js]: https://img.shields.io/badge/Vue.js-35495E?style=for-the-badge&logo=vuedotjs&logoColor=4FC08D
[Vue-url]: https://vuejs.org/
[Angular.io]: https://img.shields.io/badge/Angular-DD0031?style=for-the-badge&logo=angular&logoColor=white
[Angular-url]: https://angular.io/
[Svelte.dev]: https://img.shields.io/badge/Svelte-4A4A55?style=for-the-badge&logo=svelte&logoColor=FF3E00
[Svelte-url]: https://svelte.dev/
[Laravel.com]: https://img.shields.io/badge/Laravel-FF2D20?style=for-the-badge&logo=laravel&logoColor=white
[Laravel-url]: https://laravel.com
[Bootstrap.com]: https://img.shields.io/badge/Bootstrap-563D7C?style=for-the-badge&logo=bootstrap&logoColor=white
[Bootstrap-url]: https://getbootstrap.com
[JQuery.com]: https://img.shields.io/badge/jQuery-0769AD?style=for-the-badge&logo=jquery&logoColor=white
[JQuery-url]: https://jquery.com
