#define _WIN32_WINNT 0x0A00
#define FTXUI_IMPLEMENTATION
#define FTXUI_IMPLEMENTATION

#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/screen.hpp>

#include <asio.hpp>
#include <iostream>
#include <vector>
#include <memory>
#include <unordered_map>
#include <thread>
#include <mutex>
#include "connection.hpp"
#include "ansi.hpp"
#include "tsqueue.hpp"

using asio::ip::tcp;
std::atomic<bool> flag = true;

class Server
{
    private:
    asio::io_context _context;
    tcp::endpoint _endpoint;
    tcp::acceptor _acceptor;
    std::unordered_map <int,std::shared_ptr<connection>> con;
    std::vector <std::jthread> thread_store;
    uint16_t next_id = 1;
    std::string password = "pass";  //***** 
    std::mutex m1,m2,me,ts;
    queue message_box;
    
    public:
    Server(int port)
       :_endpoint(asio::ip::make_address("10.127.144.195"), port),
        _acceptor(_context, _endpoint)
    {
        std::cout << "        BEHOLD!! The Server has been created\n";
    }
    ~Server()
    {
        std::cout << "\ndestructor called\n";
        //Disconnect_all();
    }
    void AcceptLoop()
    {
        while(flag.load())
        {
            if(!flag.load()){return;}
            asio::ip::tcp::socket socket(_context);
            _acceptor.accept(socket);
            std::cout << "\n        new client accepted" << next_id << std::endl;
            
            m1.lock();
            con[next_id] = std::make_shared<connection>(std::move(socket));     // incorrect version - con[next_id] = std::make_shared<connection>(connection(std::move(socket)));
            m1.unlock();
            
            next_id++;
            std::cout << "\x1B[93mnew member joined the chat!\033[0m \nclient id is " << " " << next_id-1 << std::endl;     // bright yellow
            std::jthread t1(&Server::check, this, next_id-1);    //std::thread t1(check, next_id-1) very wrong to write this... got 3 error on just 1 line
            
            ts.lock();
            thread_store.push_back(std::move(t1));
            ts.unlock();
        }
    }
    void read(std::shared_ptr<connection>& sock, const int& id)
    {
        std::string msg;
        while (flag.load() && sock->_socket.is_open())
        {
            asio::error_code ec;
            asio::read_until(sock->_socket, sock->_buf, '\n', ec);
            if(ec)
            {
                me.lock();
                con.erase(id);
                me.unlock();
                std::cout << ansi::fg::cyan << "client ID: " << id << " was removed" << ansi::reset << std::endl;
                return;
            }
            std::istream is(&sock->_buf); std::getline(is,msg);
            //std::cout << ansi::fg::bright_yellow << "client ID:"<< id << ansi::fg::cend << msg << std::endl;
            message_box.put_msg(msg);
        }
    }

    std::string send_msg_All()    
    {
        std::string msg;
        std::getline(std::cin, msg);
        std::cout << std::endl;
        
        std::cout << ansi::fg::bright_red << "Server: " << ansi::fg::cend << msg << "\n";

        for(auto& [id,sock] : con)
        {
            if(sock->_socket.is_open())
            {   
                asio::write(sock->_socket, asio::buffer(msg + "\n"));
            }
            else
            {
                std::cerr << "client ID : " << id << "socket is closed" << std::endl;
            }
        }
        return msg;
    }   
    void check(const int id)    // to pass con->id
    {
        asio::read_until(con[id]->_socket,con[id]->_buf, '\n');
        std::istream is(&con[id]->_buf);
        std::string msg;
        std::getline(is, msg);
        std::cout << "Client: " << msg << "\n";  // for debugging
        if(msg == password)
        {
            std::cout << "\x1B[93mclient id:\033[0m" << " " << next_id-1 <<  "\x1B[93mhas been verified\033[0m" << std::endl;   // bright yellow
            asio::write(con[id]->_socket, asio::buffer("Welcome\n"));
            read(con[id], con[id]->ID);     // I mean... I could have just written id ...lol
        }
        else
        {
            asio::error_code ec;
            std::lock_guard lock(m2);
            con[id]->_socket.close(ec);
            con.erase(id);
            std::cerr << "\x1B[93mclient id:\033[0m" << " " << next_id-1 <<  "\x1B[93mhas been removed!\033[0m" << std::endl;   // bright yellow
            //need to terminate this thread 
        }
    }
    void Disconnect_all()
    {
        _acceptor.close();
        for(auto& [id,sock] : con)
        {
            asio::error_code ec;
    	    sock->_socket.close(ec);
        }
    }
};

int main()
{
    Server server{8000};
    std::thread accept_thread(&Server::AcceptLoop, &server);
    while(true)
    {
        std::string text = server.send_msg_All();
        if(text == "BYE")
        {
            flag.exchange(false);
            server.Disconnect_all();
            break;
        }
    }
    accept_thread.join();
    return 0;
}