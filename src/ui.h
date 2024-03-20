#pragma once
#include <memory>
#include <string>
#include <vector>

namespace Core2Client {

class Client;

void populateSensorScreen(Client* client);
void setupUserInterface(Client* client);
void updateUserInterface();
} // namespace Core2Client