#include <SFML/Graphics.hpp>

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 1200u, 1200u }), "Chess Board");
    window.setFramerateLimit(60);

	const int boardSize = 8;
    const int tileSize = 1200 / boardSize;
    bool isPressed = false;
	bool isDragging = false;
	// offset to center mouse position 
    sf::Vector2i offset;

    // test draggable shape
    sf::RectangleShape testPiece(sf::Vector2f(tileSize, tileSize));

    while (window.isOpen())
    {
        // Check for Window Close
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
    }

        // +======== Start Drag and Click ===========  
        // get mouse position
        sf::Vector2i position = sf::Mouse::getPosition(window);

        // on click
        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {

            // check if mouse is over piece
            if (not isPressed and testPiece.getGlobalBounds().contains(sf::Vector2f(position))) {
                offset = position - sf::Vector2i{ testPiece.getPosition() };
                isDragging = true;
            }

            // set shape position to mouse position - cast to floats
            if (isDragging) {
                testPiece.setPosition(static_cast<sf::Vector2f>(position - offset));
                isPressed = true;
            }

        }
        else {
            isPressed = false;
            isDragging = false;
        }
		// ========= End Drag and Click ============
        window.clear();

			  // Draw the Chess Board
        for (int row = 0; row < boardSize; ++row) {
            for (int col = 0; col < boardSize; ++col) {

				sf::RectangleShape tile(sf::Vector2f(tileSize, tileSize));
				tile.setPosition(sf::Vector2f(col * tileSize, row * tileSize));

                if ((row + col) % 2 == 0) {
                    tile.setFillColor(sf::Color(173, 216, 230));
                }
                else {
                    tile.setFillColor(sf::Color(70, 130, 180));
                }
				window.draw(tile);
            }
        }

        // test draggable shape
        window.draw(testPiece);
        window.display();
}



    return 0;
}