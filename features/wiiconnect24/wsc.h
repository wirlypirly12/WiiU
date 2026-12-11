#pragma once
#include <boost/beast/core.hpp>
#include <boost/beast/websocket.hpp>
#include <boost/beast/websocket/ssl.hpp>
#include <boost/beast/ssl.hpp>
#include <boost/asio.hpp>
#include <boost/asio/ssl.hpp>
#include <functional>
#include <string>
#include <iostream>

namespace beast = boost::beast;
namespace websocket = beast::websocket;
namespace net = boost::asio;
namespace ssl = boost::asio::ssl;
using tcp = net::ip::tcp;

class WssClient {
public:
    using MessageHandler = std::function<void(const std::string&)>;
    net::io_context ioc_;

    void setOnMessage(MessageHandler handler) {
        onMessage_ = std::move(handler);
    }

    void startReadLoop() {
        doRead();
        ioc_.run();  
    }

    WssClient()
        : ioc_(),
        ctx_(ssl::context::tlsv12_client),
        ws_(ioc_, ctx_)
    {
        ctx_.set_default_verify_paths();
        ctx_.set_verify_mode(ssl::verify_peer);
    }

    bool connect(const std::string& host, const std::string& port, const std::string& target) {
        try {
            tcp::resolver resolver(ioc_);
            auto const results = resolver.resolve(host, port);
            beast::get_lowest_layer(ws_).connect(results);

            if (!SSL_set_tlsext_host_name(ws_.next_layer().native_handle(), host.c_str()))
                throw beast::system_error(beast::error_code(
                    static_cast<int>(::ERR_get_error()),
                    net::error::get_ssl_category()));

            ws_.next_layer().handshake(ssl::stream_base::client);
            ws_.set_option(websocket::stream_base::decorator(
                [](websocket::request_type& req) {
                    req.set(beast::http::field::user_agent, "GoonerMcGeeSaysHi");
                }));
            ws_.handshake(host, target);
            connected_ = true;
            return true;  
        }
        catch (std::exception const& e) {

            return false;
        }
    }

    bool send(const std::string& message) {
        try {
            ws_.write(net::buffer(message));
            return true;
        }
        catch (std::exception const& e) {
            return false;
        }
    }

    std::string receive() {
        try {
            beast::flat_buffer buffer;
            ws_.read(buffer);
            return beast::buffers_to_string(buffer.data());
        }
        catch (std::exception const& e) {
            return "";
        }
    }

    void close() {
        try {
            ws_.close(websocket::close_code::normal);
        }
        catch (...) {}
    }

private:
    ssl::context ctx_;
    websocket::stream<beast::ssl_stream<beast::tcp_stream>> ws_;
    bool connected_ = false;
    beast::flat_buffer buffer_;
    MessageHandler onMessage_;

    void doRead() {
        ws_.async_read(buffer_,
            [this](beast::error_code ec, std::size_t) {
                if (ec) {
                    if (ec != websocket::error::closed)
                        std::cerr << "Read error: " << ec.message() << "\n";
                    return;
                }
                std::string msg = beast::buffers_to_string(buffer_.data());
                buffer_.consume(buffer_.size());
                if (onMessage_)
                    onMessage_(msg);
                doRead();
            });
    }
};