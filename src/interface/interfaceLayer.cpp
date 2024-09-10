#include "interfaceLayer.h"
#include "interface.h"

namespace Core2Client {
void InterfaceLayer::redraw() { m_interface->redraw(); }
void InterfaceLayer::setLayer(InterfaceType layer) { m_interface->setLayer(layer); }
} // namespace Core2Client