#include "client.h"
//Redirect setup and loop functions to our own namespace

void setup(){
  core2client::setup();
}

void loop(){
  core2client::loop();
}