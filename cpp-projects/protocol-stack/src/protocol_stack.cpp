#include "protocol_stack.h"
#include <iostream>

Packet ApplicationLayer::processPacket(Packet packet) {
    std::cout << "[Application] Adding application header\n";
    packet.addHeader({0xDE, 0xAD, 0xBE, 0xEF});
    return packet;
}

Packet TransportLayer::processPacket(Packet packet) {
    std::cout << "[Transport] Adding transport header (TCP-like)\n";
    packet.addHeader({0x12, 0x34}); // Port-like
    return packet;
}

Packet NetworkLayer::processPacket(Packet packet) {
    std::cout << "[Network] Adding network header (IP-like)\n";
    packet.addHeader({0x45, 0x00}); // Version/IHL, TOS
    return packet;
}

ProtocolStack::ProtocolStack() {
    appLayer_ = new ApplicationLayer();
    transportLayer_ = new TransportLayer();
    networkLayer_ = new NetworkLayer();
}

ProtocolStack::~ProtocolStack() {
    delete appLayer_;
    delete transportLayer_;
    delete networkLayer_;
}

void ProtocolStack::send(Packet packet) {
    std::cout << "\n=== Sending Packet ===\n";
    
    // Process through layers (add headers)
    packet = appLayer_->processPacket(packet);
    packet = transportLayer_->processPacket(packet);
    packet = networkLayer_->processPacket(packet);
    
    std::cout << "Packet size: " << packet.size() << " bytes\n";
    std::cout << "Sending raw data...\n";
}

void ProtocolStack::receive(const std::vector<uint8_t>& rawData) {
    std::cout << "\n=== Receiving Packet ===\n";
    
    Packet packet(rawData);
    
    // Process through layers (remove headers)
    std::vector<uint8_t> networkHeader = packet.removeHeader(2);
    std::cout << "[Network] Removed network header\n";
    
    std::vector<uint8_t> transportHeader = packet.removeHeader(2);
    std::cout << "[Transport] Removed transport header\n";
    
    std::vector<uint8_t> appHeader = packet.removeHeader(4);
    std::cout << "[Application] Removed application header\n";
    
    std::cout << "Received payload: " << packet.size() << " bytes\n";
}



