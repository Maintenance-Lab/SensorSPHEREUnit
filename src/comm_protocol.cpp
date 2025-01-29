#include "comm_protocol.h"
#include "MQTT.h"
#include <PubSubClient.h>
#include "utils/logging.h"

namespace Core2Client {
namespace MQTT {
static String s_handshakeTopic = "data/handshake/cfg";
static String s_heartbeatTopic = "data/hartbeat/cfg";


void Comm_Protocol::announce() {
    s_pubSubClient.publish(s_handshakeTopic.c_str(), "Hello, world!");
    LOGLN("Announced to gateway:" + s_handshakeTopic);
}

void Comm_Protocol::hartbeat() {
    s_pubSubClient.publish(s_heartbeatTopic.c_str(), "I'm still alive!");
}
} // namespace MQTT
} // namespace Core2Client