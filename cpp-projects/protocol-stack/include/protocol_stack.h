#pragma once

#include <vector>
#include <cstdint>

class Packet {
public:
    Packet(const std::vector<uint8_t>& data) : data_(data) {}
    
    void addHeader(const std::vector<uint8_t>& header) {
        data_.insert(data_.begin(), header.begin(), header.end());
    }
    
    std::vector<uint8_t> removeHeader(size_t headerSize) {
        std::vector<uint8_t> header(data_.begin(), data_.begin() + headerSize);
        data_.erase(data_.begin(), data_.begin() + headerSize);
        return header;
    }
    
    const std::vector<uint8_t>& getData() const { return data_; }
    size_t size() const { return data_.size(); }

private:
    std::vector<uint8_t> data_;
};

class ProtocolLayer {
public:
    virtual ~ProtocolLayer() = default;
    virtual Packet processPacket(Packet packet) = 0;
};

class ApplicationLayer : public ProtocolLayer {
public:
    Packet processPacket(Packet packet) override;
};

class TransportLayer : public ProtocolLayer {
public:
    Packet processPacket(Packet packet) override;
};

class NetworkLayer : public ProtocolLayer {
public:
    Packet processPacket(Packet packet) override;
};

class ProtocolStack {
public:
    ProtocolStack();
    ~ProtocolStack();
    
    void send(Packet packet);
    void receive(const std::vector<uint8_t>& rawData);

private:
    ApplicationLayer* appLayer_;
    TransportLayer* transportLayer_;
    NetworkLayer* networkLayer_;
};



