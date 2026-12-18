#include "Server.h"

void Server::init()
{
	if (listener == nullptr)
	{
	listener = std::make_unique<sf::TcpListener>();
	}
	//bind the listener to a port
	if (listener->listen(53000) != sf::Socket::Status::Done)
	{
	std::cout << "couldnt bind listener to port 53000." << std::endl;
	}
}

void Server::run()
{
	//ets the host chat at the same time as the server waiting for a client(S)
	std::thread input_thread([&] {input(); });
	input_thread.detach();

	while (running)
	{
	//add new connection to the connections vector
	sf::TcpSocket& c_sock = *connections.emplace_back(std::make_unique<sf::TcpSocket>());

		// checks that the new connection finishes properly
		if (listener->accept(c_sock) != sf::Socket::Status::Done)
		{
		//connection didnt finish properly remove it
		connections.pop_back();
		std::cout << "connection failed server side" << std::endl;
		continue;
		}

		std::cout << "client connected @ " << c_sock.getRemotePort() << std::endl;

		//created a thread that listens to the connected socket constructed inside the workers vector
		workers.emplace_back([&] {
			listen(c_sock);
			std::cout << "disconnect detected" << std::endl;
			std::lock_guard<std::mutex> lck(mutex); //guard access to connection vecto

			for (int i = 0; i < connections.size(); i++)
			{
				if (connections[i]->getRemotePort() == c_sock.getRemotePort())
				{
				connections.erase(std::next(connections.begin(), i));
				break;
				}
			}
		});
	}
}

void Server::listen(sf::TcpSocket& c_socket)
{
	//keep socket active until connection is not valid
	bool continue_receiving = true;

	char data[1028];
	std::size_t received;

	while (continue_receiving)
	{
	sf::Socket::Status status = c_socket.receive(data, 1028, received);

		if (status == sf::Socket::Status::Disconnected)
		{
		continue_receiving = false;
		std::cout << "Disconnected" << std::endl;
		break; //stop here so no empty messages get sent
		}

		if (received < 1028) { data[received] = '\0'; }
		relay(data, c_socket);

		std::cout << reinterpret_cast<char*>(data) << std::endl;
	}

	c_socket.disconnect();
}

void Server::relay(std::string buffer, sf::TcpSocket& c_socket)
{
	char* message = reinterpret_cast<char*>(buffer.data());

	std::lock_guard<std::mutex> lck(mutex);

	for (std::unique_ptr<sf::TcpSocket>& connection : connections)
	{
		if(connection->getRemotePort() != c_socket.getRemotePort())
		{
		connection->send(message, buffer.size());
		}
	}
}

void Server::input()
{
	while(running)
	{
	std::string str;
	std::getline(std::cin, str);
	std::cin.clear();

		std::lock_guard<std::mutex> lck(mutex);
		for(std::unique_ptr<sf::TcpSocket>& connection : connections)
		{
		connection->send(reinterpret_cast<char*>(str.data()), str.length());
		}
	}
}
