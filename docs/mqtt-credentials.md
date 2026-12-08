# MQTT credentials per Unit

User story: *As an administrator, I want every SensorSPHERE Unit to have its own
MQTT credentials, so that only authorised Units can connect to the MQTT broker.*

Previously, every Unit logged in with the shared, hardcoded account
`admin` / `coolrobot` (`src/communication/MQTT.cpp`), and the broker even
allowed anonymous access. One leaked firmware image therefore exposed every
Unit. Now each Unit has its own account, issued and revoked on the Gateway.

This document covers the **Unit side**. The broker side (accounts, ACL, the
`mqtt_credentials.sh` script) is documented in the Gateway repository:
`SensorSPHEREGateway/docs/mqtt-credentials.md`, on branch
`feature/unique-mqtt-credentials`.

## How it works

```
 Gateway admin                         Unit                              Mosquitto (Gateway)
 ─────────────                         ────                              ───────────────────
 mqtt_credentials.sh add-unit <MAC>
   -> prints unit-<mac> + password
                                       WiFi setup portal:
                                       WiFi + MQTT username/password
                                       -> stored in NVS ("mqtt")
                                       CONNECT (client id = MAC,
                                                user/pass from NVS)  ──────►  checks passwd file
                                                                              checks ACL per topic
                                       ◄──────────────────────────────────── CONNACK 0 / 4 / 5
```

| Item | Where |
|------|-------|
| Storage | NVS (ESP32 `Preferences`), namespace `mqtt`, keys `user` and `pass` |
| Code | `src/communication/mqttCredentials.{h,cpp}` |
| Default username | `unit-` + MAC in lowercase without colons, e.g. `unit-a04e37112233` (the Gateway script generates the same name) |
| Entering credentials | Extra fields **MQTT username** / **MQTT password** on the WiFi page of the setup portal (`src/states/configWifiState.cpp`) |
| Connecting | `MQTT::updateConnection()` uses the stored credentials. Without credentials it doesn't try to connect. |
| Rejected login | CONNACK 4 (bad username/password) or 5 (not authorised) sets `MQTT::areCredentialsRejected()` |

### Behaviour on the device

* **No credentials stored**: the online mode always opens the setup portal, even
  when a WiFi network is already saved. The screen says
  "3. Pick Wi-Fi + MQTT password".
* **Password field left empty**: the stored password is kept. When there is no
  stored password, the portal opens again.
* **Broker refuses the credentials** (wrong or revoked): the Connecting screen
  shows **LOGIN REJECTED**. Button **A (RE-ENTER)** clears the stored credentials
  and opens the setup portal.
* The password is never shown or pre-filled in the portal, and it is not logged.

## Setting up a Unit

1. On the Gateway, run `scripts/mqtt_credentials.sh add-unit <MAC>`. The MAC
   address is on the Unit's Info screen (the "i" icon). Write down the password
   that is printed.
2. On the Unit, choose the online (SensorSPHERE) mode. The portal opens.
3. With a phone, connect to WiFi `SensorSPHERE_XXXX` and pick the Gateway WiFi.
   Leave the **MQTT username** as it is and enter the **MQTT password**. Save.
4. The Unit connects to the Gateway and the handshake starts.

## Test plan (acceptance criteria)

| # | Acceptance criterion | Test | Expected |
|---|----------------------|------|----------|
| 1 | Two different Units can connect with their own credentials | `add-unit` for Unit A and Unit B, enter each password on its Unit | Both Units complete the handshake. The Gateway log shows both MACs. |
| 2 | A Unit can't connect with another Unit's credentials | Enter Unit B's username/password on Unit A | The Unit connects, but every publish/subscribe on `op/<MAC-A>/…` is denied by the ACL. The handshake never completes and nothing from A reaches the Gateway. |
| 3 | A Unit with invalid credentials is refused | Enter a wrong password on Unit A | The Unit shows **LOGIN REJECTED**. Mosquitto logs `not authorised`. |
| 3b | Revoked credentials are refused | `revoke-unit <MAC-A>` while A is connected | A is disconnected, then shows **LOGIN REJECTED**. Unit B keeps working. |
| 4 | No shared credentials in the source code | `git grep -n coolrobot` in the Unit repo | No hits in `src/` |
| 5 | Broker refuses anonymous clients | `mosquitto_pub -h <gw> -t test -m x` | `Connection Refused: not authorised` |

Broker-only tests with `mosquitto_pub`/`mosquitto_sub` (no Unit needed) are in
the Gateway documentation.

### Test results

> Fill in after testing on real hardware.

| # | Date | Tester | Result | Notes |
|---|------|--------|--------|-------|
| 1 | | | | |
| 2 | | | | |
| 3 | | | | |
| 3b | | | | |
| 4 | | | | |
| 5 | | | | |

## Known limitations / follow-up

* MQTT runs over plain TCP (port 1883), so credentials go over the Gateway WiFi
  unencrypted. The Gateway WiFi is WPA2-protected, but TLS (port 8883) would be
  the next step.
* Credentials in NVS aren't encrypted (ESP32 NVS encryption/flash encryption is
  off). Someone with physical access to the Unit could read them. The impact is
  limited to that one Unit, and its account can be revoked.
* The Gateway `forward` service still has hardcoded credentials for the *cloud*
  broker (`apps/forward.cpp`). That is outside this user story (it is not about
  the Units).
