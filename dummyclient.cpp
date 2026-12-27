#define _WIN32_WINNT 0x0A00

#include <iostream>
#include <asio.hpp>
#include <asio/ts/buffer.hpp>
#include <asio/ts/internet.hpp>
#include <thread>
#include <string>
#include <string_view>

namespace color 
{
    constexpr std::string_view black   = "\x1B[30m";
    constexpr std::string_view red     = "\x1B[31m";
    constexpr std::string_view green   = "\x1B[32m";
    constexpr std::string_view yellow  = "\x1B[33m";
    constexpr std::string_view blue    = "\x1B[34m";
    constexpr std::string_view magenta = "\x1B[35m";
    constexpr std::string_view cyan    = "\x1B[36m";
    constexpr std::string_view white   = "\x1B[37m";

    constexpr std::string_view cend    = "\x1B[0m";
}

using asio::ip::tcp;

class client
{
	asio::io_context _context;
    tcp::endpoint _endpoint; //{asio::ip::make_address("10.11.167.195"),28766};
	tcp::socket _socket;
	std::string password = "22nz3q[c?c'_v_RkWf{7nTi<`iy8,#\n";
	std::jthread t1;
	std::atomic<bool> isbroken = true;

public:
	client(std::string ip, uint16_t port)
	:_endpoint(asio::ip::make_address(ip), port),
	_socket(_context)
	{
		std::cout << color::cend <<			"client initialized\n" << color::cend;
	}
	~client
	()
	{
		Disconnect();
	}
	bool Connect()
	{
		_socket.connect(_endpoint);
		asio::write(_socket,asio::buffer(password));

		asio::streambuf buffer;
		asio::read_until(_socket,buffer,'\n');  //don't put double qoutes on \n
		std::istream is(&buffer);
		std::string reply;
		std::getline(is,reply);
		if(reply=="no")
		{
			std::cerr<<"Incorrect Password\n";
			return false;
		}
		else
		{
			std::cout<<reply;
			t1 = std::jthread(&client::get_msg, this);
			return true;
		}
	}

	void Disconnect()
	{
		asio::error_code ec;
    	_socket.close(ec);
    }
	void get_msg()
	{
		while(isbroken.load())
		{
		asio::streambuf buf;
		asio::read_until(_socket, buf, '\n');
		std::istream is(&buf);
		std::string msg;
		std::getline(is, msg);
		std::cout << "\033[1;32m\nMessage from Server\033[0m: " << msg << "\n";
		//std::cout << "\033]Message from Server\033[0m " << msg << "\n";
		}
	}

	void write()
	{
		std::string msg;
		while(true)
		{
			std::getline(std::cin,msg);
			std::cout << "\033[1;32m\nYou:\033[0m " << msg << std::endl;
			asio::write(_socket,asio::buffer(msg +'\n'));
			if(msg == "BYE"){ isbroken.exchange(false); break;}
		}
	}
};

int main()
{
	client client1("10..",8000);  // ****
	bool flag = client1.Connect();
	if(flag == true)
	{
		client1.write();
	}
	return 0;
}

