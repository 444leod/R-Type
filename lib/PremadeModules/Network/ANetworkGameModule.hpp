#ifndef A_NETWORK_GAME_MODULE_HPP
#define A_NETWORK_GAME_MODULE_HPP

#include <Engine/AScene.hpp>
#include <Engine/Modules/AGameModule.hpp>

#include "APacketHandlerSceneModule.hpp"
#include <Network/NetworkAgent.hpp>

#include <SFML/Graphics.hpp>
#include <queue>
#include <sstream>

class ANetworkGameModule : public engine::AGameModule, public ntw::NetworkAgent
{
  public:
    explicit ANetworkGameModule(const std::uint32_t& port = 0) : AGameModule(), NetworkAgent(port) {}

    ~ANetworkGameModule() override = default;

    void start(engine::AScene& scene) override
    {
        const auto packetHandlerSceneModule = scene.getModule<APacketHandlerSceneModule>();

        if (packetHandlerSceneModule == nullptr)
        {
            this->_packetHandler = &ANetworkGameModule::_doNothing;
        }
        else
        {
            this->_packetHandler = &ANetworkGameModule::_handlePacket;
        }
        _packetHandlerSceneModule = packetHandlerSceneModule;

        for (auto& [endpoint, packet] : _storedPackets)
        {
            (this->*_packetHandler)(endpoint, packet);
        }
        _storedPackets.clear();
    }

    void stop() override { this->_packetHandler = &ANetworkGameModule::_doNothing; }

    void refresh(engine::AScene& scene) override
    {
        const auto packetHandlerSceneModule = scene.getModule<APacketHandlerSceneModule>();

        if (packetHandlerSceneModule == nullptr)
        {
            this->_packetHandler = &ANetworkGameModule::_doNothing;
        }
        else
        {
            this->_packetHandler = &ANetworkGameModule::_handlePacket;
        }
        this->_packetHandlerSceneModule = packetHandlerSceneModule;
    }

    void update(ecs::Registry& registry) override
    {
        while (!this->_packetQueue.empty())
        {
            const auto& [endpoint, packet] = this->_packetQueue.front();
            this->_send(endpoint, packet);
            this->_logPacket("Sent", endpoint, packet);
            this->_packetQueue.pop();
        }

        for (auto& [src, packet] : _packets)
            (this->*_packetHandler)(src, packet);

        _packets.clear();
    }

    void addClient(const ntw::ClientInformation& endpoint) { this->_clients.push_back(endpoint); }

    void removeClient(const std::uint32_t& id)
    {
        const auto it = std::ranges::find_if(this->_clients, [id](const ntw::ClientInformation& client) { return client.id == id; });

        if (it == this->_clients.end())
            return;
        this->_clients.erase(it);
    }

    void removeClient(const asio::ip::udp::endpoint& endpoint)
    {
        const auto it = std::ranges::find_if(this->_clients, [endpoint](const ntw::ClientInformation& client) { return client.endpoint == endpoint; });

        if (it == this->_clients.end())
            return;
        this->_clients.erase(it);
    }

    void removeClient(const std::string& name)
    {
        const auto it = std::ranges::find_if(this->_clients, [name](const ntw::ClientInformation& client) { return client.name == name; });

        if (it == this->_clients.end())
            return;
        this->_clients.erase(it);
    }

    void sendPacket(const std::uint32_t& clientId, ntw::UDPPacket& packet)
    {
        const auto it = std::ranges::find_if(this->_clients, [clientId](const ntw::ClientInformation& client) { return client.id == clientId; });

        if (it == this->_clients.end())
            return;
        _lastPacket = std::pair(it->endpoint, packet);
        this->sendPacket(it->endpoint, packet);
    }

    void sendPacket(const std::string& name, const ntw::UDPPacket& packet)
    {
        const auto it = std::ranges::find_if(this->_clients, [name](const ntw::ClientInformation& client) { return client.name == name; });

        if (it == this->_clients.end())
            return;
        _lastPacket = std::pair(it->endpoint, packet);
        this->sendPacket(it->endpoint, packet);
    }

    void sendPacket(const asio::ip::udp::endpoint& endpoint, const ntw::UDPPacket& packet) { _packetQueue.emplace(endpoint, packet); }

    void sendPacket(const ntw::UDPPacket& packet)
    {
        for (const auto& client : this->_clients)
        {
            _packetQueue.emplace(client.endpoint, packet);
        }
    }

    void resend()
    {
        if (!_lastPacket.has_value())
            return;

        if (std::holds_alternative<std::pair<asio::ip::udp::endpoint, ntw::UDPPacket>>(_lastPacket.value()))
        {
            const auto& [endpoint, packet] = std::get<std::pair<asio::ip::udp::endpoint, ntw::UDPPacket>>(_lastPacket.value());
            this->sendPacket(endpoint, packet);
        }
        else
        {
            const auto& packet = std::get<ntw::UDPPacket>(_lastPacket.value());
            this->sendPacket(packet);
        }
    }

    [[nodiscard]] std::vector<ntw::ClientInformation> clients() const { return this->_clients; }

    void connect(const std::string& ip, const std::uint32_t& port, const std::string& userName)
    {
        const auto addr = asio::ip::address::from_string(ip);
        const auto server = asio::ip::udp::endpoint(addr, port);

        ntw::UDPPacket packet;

        packet << PACKET_TYPE::CONNECT;
        packet << userName;
        this->_clients.emplace_back(server, "Server");
        this->sendPacket(server, packet);
    }

  protected:
    void _onPacketReceived(const asio::ip::udp::endpoint& src, ntw::UDPPacket& packet) override
    {
        // std::cout << "Packet received from " << src << std::endl;
        _logPacket("Received", src, packet);
        _packets.emplace_back(src, packet);
    }

    void _storePacket(const asio::ip::udp::endpoint& src, ntw::UDPPacket& packet) { _storedPackets.emplace_back(src, packet); }

    void _doNothing(const asio::ip::udp::endpoint& src, ntw::UDPPacket& packet)
    {
        (void)src;
        (void)packet;
        std::cout << "No packet handler" << std::endl;
    }

    void _handlePacket(const asio::ip::udp::endpoint& src, ntw::UDPPacket& packet) { _packetHandlerSceneModule->handlePacket(src, packet); }

    void _logPacket(const std::string& type, const asio::ip::udp::endpoint& endpoint, const ntw::UDPPacket& packet)
    {
        std::ostringstream oss;

        auto packetCopy = packet;
        PACKET_TYPE packetType;
        packetCopy >> packetType;

        const auto packetTypeStr = packetTypeToString.find(packetType);
        std::string finalPacketType = packetTypeStr != packetTypeToString.end() ? packetTypeStr->second : "Unknown";
        oss << type << " | " << endpoint << " | "
            << "Seq: " << packet.sequence_number << ", "
            << "Ack: " << packet.ack_number << ", " << finalPacketType << ", "
            << "Size: " << packet.size() << " bytes: " << packet.payload;
    }

  protected:
    void (ANetworkGameModule::*_packetHandler)(const asio::ip::udp::endpoint& src, ntw::UDPPacket& packet) = &ANetworkGameModule::_storePacket;

    std::vector<ntw::ClientInformation> _clients;

    std::vector<std::pair<asio::ip::udp::endpoint, ntw::UDPPacket>> _storedPackets;

    std::shared_ptr<APacketHandlerSceneModule> _packetHandlerSceneModule;

    std::optional<std::variant<std::pair<asio::ip::udp::endpoint, ntw::UDPPacket>, ntw::UDPPacket>> _lastPacket;

    std::queue<std::pair<asio::ip::udp::endpoint, ntw::UDPPacket>> _packetQueue;

    std::deque<std::string> _logs;

    // list of packet received
    std::vector<std::pair<asio::ip::udp::endpoint, ntw::UDPPacket>> _packets;
};

#endif // A_NETWORK_GAME_MODULE_HPP
