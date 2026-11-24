#pragma once
#include "interface/interface.h"
#include <ArduinoJson.h>
#include "utils/constants.h"

// Macro for generating a function which returns the state name. Should be defined in all state classes.
#define DEFINE_STATE_NAME(CLASS_NAME)                                                                                  \
    const char* getName() const override { return #CLASS_NAME; }

namespace Core2Client {
class Context;
class MQTTTopic;

class State {
  public:
    virtual ~State() {}

    // Called when the state becomes active.
    virtual void enter(Context& ctx) = 0;

    virtual void loop(Context& ctx) = 0;

    // Called when the state becomes inactive.
    virtual void exit(Context& ctx) = 0;

    // Draw the state on the screen. Used by the interface to only drawn when a redraw is needed.
    virtual void draw(Interface& interface) = 0;

    // Full-screen states draw their own header and status chrome.
    virtual bool isFullScreen() const { return false; }

    // Called when a MQTT message is received.
    virtual void onMQTTMessage(Context& ctx, const MQTTTopic& topic, StaticJsonDocument<MAX_JSON_SIZE>& json) {}

    virtual const char* getName() const = 0;
};
} // namespace Core2Client
