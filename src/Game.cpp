
#include "Game.h"
#include "Tile.h"
#include <iostream>
#include <thread>

Game::Game(sf::RenderWindow& game_window)
  : window(game_window)
{
  
}

Game::~Game()
{
    
}

bool Game::init()
{
    board = std::make_shared<Board>(window);
    board->init();   

    if (!font.openFromFile("../Data/Fonts/OpenSans-Bold.ttf"))
    {
     std::cout << "font did not load" << std::endl;
     return false;
    }

    
    host_button = std::make_unique<sf::Text>(font, "Host Game", 80);
    host_button->setPosition({900.0f,150.0f });

    join_button = std::make_unique<sf::Text>(font, "Join Game", 80);
    join_button->setPosition({900.0f,350.0f });

    return true;
}

void Game::update(float dt)
{

}

void Game::render()
{
    board->render();    

    if (game_state == MENU)
    {
     window.draw(*host_button);
     window.draw(*join_button);
    }
}

void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{
    if (game_state == MENU)
    {
        if (host_button->getGlobalBounds().contains(sf::Vector2f(event->position)))
        {
         game_state = GAME;
         std::cout << "creating server." << std::endl;
         server = std::make_unique<Server>();
         server->init();

         //run never finishes it runs on its own thread and the game doesn't hang
         std::thread server_thread([&] {server->run(); });
         server_thread.detach();
        }
        else if (join_button->getGlobalBounds().contains(sf::Vector2f(event->position)))
        {
         game_state = GAME;
         std::cout << "attempting to connect to Server." << std::endl;
         client = std::make_unique<Client>();
         client->connect();
         //same again but for clientside
         std::thread client_thread([&] {client->run(); });
         client_thread.detach();
        }
    }
    else
    {
        board->mouseButtonPressed(event);
    }
}

void Game::mouseButtonReleased(const sf::Event::MouseButtonReleased* event)
{
    board->mouseButtonReleased(event);    
}

void Game::keyPressed(const sf::Event::KeyPressed* event)
{

}

void Game::keyReleased(const sf::Event::KeyReleased* event)
{

}

void Game::mouseMoved(const sf::Event::MouseMoved* event)
{
    board->mouseMoved(event);
}




