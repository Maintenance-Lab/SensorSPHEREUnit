#pragma once
#include <memory>
#include <string>
#include <vector>

namespace Core2Client {

class Client;
class Sensor;

void populateSensorScreen(Client* client);
void setupUserInterface(Client* client);
void updateUserInterface();
void appendToConsole(const Sensor* sensor, const std::string& newText);
} // namespace Core2Client