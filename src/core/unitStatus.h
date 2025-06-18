#pragma once

namespace Core2Client {
enum class UnitStatus {
    MEASURING,
    IDLE,
    NONE,
}

class UnitStatus {
  public:
    void set(UnitStatus status) { s_unitStatus = status; }




    
    UnitStatus get() { return s_unitStatus; }

  private:
    static UnitStatus s_unitStatus;
}
} // namespace Core2Client