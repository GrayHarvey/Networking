
#include "Game.h"
#include "Tile.h"
#include <iostream>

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


    host_button.setPosition({ 875,250 });
    host_button.setScale({ 2.5,2.5 });
    join_button.setPosition({ 890,450 });
    join_button.setScale({ 2.5,2.5 });
    return true;
}


void Game::update(float dt)
{

}

void Game::render()
{
    board->render(); 
    window.draw(host_button);
    window.draw(join_button);
}

void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{
    board->mouseButtonPressed(event);
    if (game_state == MENU)
    {
        if (host_button.getGlobalBounds().contains(sf::Vector2f(event->position)))
        {
            game_state = GAME;
            std::cout << "Creating server." << std::endl;
            server = std::make_unique<Server>();
            server->init();
            server->run();
        }
        else if (join_button.getGlobalBounds().contains(sf::Vector2f(event->position)))
        {
            game_state = GAME;
            std::cout << "Attempting to connect to Server." << std::endl;
            client = std::make_unique<Client>();
            client->connect();
            client->run();
        }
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




