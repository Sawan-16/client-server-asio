#pragma once 
#include <asio.hpp>
#include <iostream>

using asio::ip::tcp;
class connection
{
public:
    tcp::socket _socket;            //socket before endpoint
    tcp::endpoint _endpoint{};      
    asio::streambuf _buf;
    bool authenticated = false;
    int ID{};
public:
    connection(tcp::socket socket)
    : _socket(std::move(socket)),
    _endpoint(_socket.remote_endpoint())
    {
        std::cout<<"\033[1;31session started\033[0m"<<std::endl;
    }
};