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
        <li><a href="#prerequisites">Prerequisites</a></li>
        <li><a href="#installation">Installation</a></li>
        <li><a href="#configuration">Configuration</a></li>
        <li><a href="#running-the-project">Running the Project</a></li>
      </ul>
    </li>
    <li><a href="#database-structure">Database Structure</a></li>
    <li><a href="#tech-stack">Tech Stack</a></li>
    <li><a href="#future-features">Future Features</a></li>
    <li><a href="#license">License</a></li>
  </ol>
</details>

## About the Unit
Welcome to the **SensorSPHEREUnit** repository, a core component of the SensorSPHERE project, which aims to improve how companies and students interact with real-time sensor data. The SensorSPHERE project facilitates seamless integration of microcontroller devices equipped with various sensors, enabling users to conduct experiments and access sensor data through a dedicated web environment.

The SensorSPHEREUnit is responsible for the direct interaction with the hardware - specifically, M5Stack devices equipped with sensors. It uses MQTT for communication, allowing devices to connect to a broker and recieve data from and transmit data back to the server during experiments. This repository contains the source code necessary for setting up and managing the M5Stack devices, including firmware development using PlatformIO and C++.

The Unit is the component of the system that actively collects the data and sends it to the Gateway. The instructions for each measurement are send to the Unit by the Portal via the Gateway. With these instructions a custom measuring frequency can be set and for each measurement session different sensors can be enabaled and disabled. Via the same route 

To get a better overview of the complete system and how the SensorSPHERE Unit fits within that system **please refer to our dedicated documentation page:** <a href="https://github.com/Maintenance-Lab/SensorSPHEREDocs"><strong>Explore the docs »</strong></a>

_Note: The current structure and features reflect an ongoing development process, and some components may not yet represent the final implementation._


### Installation
Below are the steps to install and set up the SensorSPHERE Unit on a M5 Stack.

1. Clone the repository
   ```sh
    git clone git@github.com:Maintenance-Lab/SensorSPHEREUnit.git
   ```
2. Install PlatformIO
  To compile and upload the software to your microcontroller/Unit, PlatformIO is needed. Use the <a href="https://docs.platformio.org/en/latest/integration/ide/pioide.html"><strong>PlatformIo IDE VSCode Extension</strong></a>(our preffered version) or use <a href="https://docs.platformio.org/en/latest/core/index.html"><strong>PlatformIO Core</strong></a>.
3. Lastly build and upload the code to the microcontroller

<p align="right">(<a href="#readme-top">back to top</a>)</p>


### Running the Project
The library dependencies for which the project was last checked is:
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


## Usage
To use the SensorSPHERE Unit, follow these steps:
1. Build and upload the SensorSPHERE Unit software to the M5 Stack
2. Turn on the M5 stack and make sure <a href="https://github.com/Maintenance-Lab/SensorSPHEREPortal">SensorSPHERE Portal</a> and <a href="https://github.com/Maintenance-Lab/SensorSPHEREGateway">SensorSPHERE Gateway</a> are running.
3. On a separate device connect to the wifi hotspot hosted by the Unit. Once connected, the user is prompted to fill in the network name and password of the wifi that is hosted by the SensorSPHEREGateway. After doing this the Unit and Gateway will be connected.
4. Send instructions to the Unit by starting a measurement session in the Portal.

<p align="right">(<a href="#readme-top">back to top</a>)</p>

## Key Features

MQTT Protocol Support: Enables efficient messaging between M5Stack devices and the SensorSPHEREGateway.
Flexible Sensor Integration: Designed to detect and work with various sensors, allowing for diverse experimental setups.
Scheduled Experiment Execution: Devices can be configured to start experiments at predetermined times.
Real-Time Data Transmission: Supports the sending of sensor data in real-time during experiments.

<p align="right">(<a href="#readme-top">back to top</a>)</p>


## Future Features

See the [open issues](https://github.com/Maintenance-Lab/SensorSPHEREUnit/issues) for a full list of proposed features (and known issues).

<p align="right">(<a href="#readme-top">back to top</a>)</p>


## License
This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

<p align="right">(<a href="#readme-top">back to top</a>)</p>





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
