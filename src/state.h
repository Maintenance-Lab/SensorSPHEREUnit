#pragma once

#define DEFINE_STATE_NAME(CLASS_NAME)                                                                                  \
    const char* getName() const override { return #CLASS_NAME; }

namespace Core2Client {
class Context;

class State {
  public:
    virtual ~State() {}

    virtual void onEnter(Context& ctx) = 0;
    virtual void onUpdate(Context& ctx) = 0;
    virtual void onExit(Context& ctx) = 0;

    virtual const char* getName() const = 0;
};
} // namespace Core2Client