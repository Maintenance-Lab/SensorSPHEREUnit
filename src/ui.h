#pragma once
#include <memory>
#include <string>
#include <vector>
#include <M5Core2.h>

namespace Core2Client {

class Client;
class Sensor;
class Unit;

void populateSensorScreen(Client* client);
void setupUserInterface(Client* client, const String& title);
void updateUserInterface();
void appendToConsole(const Unit* unit, const String& newText);
} // namespace Core2Client