#include <vector>
#include "sensor.h"

namespace Core2Client {
class Mediator {
    private:
    //std::vector<Sensor*> sensors;
    public:
        void gatherDataLoop();
};
} // namespace Core2Client