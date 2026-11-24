#pragma once
#include "state.h"
#include <M5Core2.h>

namespace Core2Client {
static constexpr int GRAPH_BUFFER_SIZE = 60;
static constexpr int GRAPH_MARGIN_LEFT = 30;
static constexpr int GRAPH_MARGIN_RIGHT = 10;
static constexpr int GRAPH_MARGIN_TOP = 10;
static constexpr int GRAPH_MARGIN_BOTTOM = 30;
static constexpr int GRAPH_WIDTH = 320 - GRAPH_MARGIN_LEFT - GRAPH_MARGIN_RIGHT;
static constexpr int GRAPH_HEIGHT = 240 - GRAPH_MARGIN_TOP - GRAPH_MARGIN_BOTTOM;

enum class GraphAxis { X, Y, Z };

class GraphState : public State {
  public:
    GraphState();
    virtual ~GraphState() {}

    void enter(Context& ctx) override;
    void loop(Context& ctx) override;
    void exit(Context& ctx) override;
    void draw(Interface& interface) override;
    void onMQTTMessage(Context& ctx, const MQTTTopic& topic, StaticJsonDocument<MAX_JSON_SIZE>& json) override;

    DEFINE_STATE_NAME(GraphState);

  private:
    int m_bufferIndex = 0;
    float m_buffer[GRAPH_BUFFER_SIZE][3]; // x, y, z acceleration values
    GraphAxis m_currentAxis = GraphAxis::X;
    bool m_graphEnabled = true;
    uint32_t m_lastUpdate = 0;
};

} // namespace Core2Client