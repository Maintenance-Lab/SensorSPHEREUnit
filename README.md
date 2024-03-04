# SensorSPHEREUnit

Welcome to the SensorSPHEREUnit repository, a core component of the SensorSPHERE project, which aims to improve how companies and students interact with real-time sensor data. The SensorSPHERE project facilitates seamless integration of microcontroller devices equipped with various sensors, enabling users to conduct experiments and access sensor data through a dedicated web environment.

## Overview

The SensorSPHEREUnit is responsible for the direct interaction with the hardware - specifically, M5Stack devices equipped with sensors. It uses MQTT for communication, allowing devices to connect to a broker and recieve data from and transmit data back to the server during experiments. This repository contains the source code necessary for setting up and managing the M5Stack devices, including firmware development using PlatformIO and C++.

## Key Features

- **MQTT Protocol Support:** Enables efficient messaging between M5Stack devices and the SensorSPHEREGateway.
- **Flexible Sensor Integration:** Designed to detect and work with various sensors, allowing for diverse experimental setups.
- **Scheduled Experiment Execution:** Devices can be configured to start experiments at predetermined times.
- **Real-Time Data Transmission:** Supports the sending of sensor data in real-time during experiments.
