#pragma once
namespace Core2Client {
namespace MQTT{
class Communication {
    private:
    public:

    /**
     * Initializes the handshake and hearbeat topic
     */
    static void initialize();

    /**
     * Sends initial dicover message to gateway.
     * This function sends a discovery message to the gateway once
     * on startup or untill the message is received. This happens after
     * WiFi-connection is confirmed.
     */
    static void handshake();

    /**
     * Sends keep-alive message to gateway.
     * This function periodically sends a keep-alive message to the gateway,
     * ensuring it that it can be still be used for measuring.
     */
    static void heartbeat();


}; // class Communication
} // namespace MQTT
} // namespace Core2Client