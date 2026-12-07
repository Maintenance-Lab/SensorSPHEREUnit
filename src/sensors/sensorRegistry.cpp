#include "sensorRegistry.h"
#include "units/ENV3.h"
#include "units/IMU_ext.h"
#include "units/IMU_int.h"
#include "units/IMU_BMI270.h"
#include "units/Microphone.h"
#include "units/TOF.h"

namespace Core2Client {

static IMU_ext s_imu_ext;
static IMU_int s_imu_int;
static IMU_BMI270 s_imu_bmi270;
static TOF s_tof;
static Microphone s_microphone;
static ENV3 s_env3;

static std::vector<Unit*> s_units;

// TODO: add multiplexer support
void SensorRegistry::gatherConnectedSensors() {
    static std::vector<Unit*> m_unitsToTest = {&s_imu_ext, &s_imu_int, &s_imu_bmi270, &s_tof, &s_microphone, &s_env3};
    s_units.clear();
    for (auto* unit : m_unitsToTest) {
        LOG("Testing sensor ");
        LOG(unit->getModel());

        if (unit->testSensorConnection()) {
            LOGLN("...success");
            s_units.push_back(unit);
            unit->initializeConfiguration();
        } else {
            LOGLN("...failed");
        }
    }
}

void SensorRegistry::gatherDataLoop() {
    for (auto& unit : s_units) {
        unit->gatherData();
    }
}

const std::vector<Unit*>& SensorRegistry::getConnectedUnits() { return s_units; }

bool SensorRegistry::sensorsDiscovered() { return !s_units.empty(); }

} // namespace Core2Client
