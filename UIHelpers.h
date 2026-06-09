#pragma once
#include <SFML/Graphics.hpp>

namespace UIHelpers {

    // Helper function to draw a rounded rectangle in SFML
    inline void drawRoundedRect(sf::RenderWindow& window, sf::Vector2f position, sf::Vector2f size, float radius, sf::Color fillColor, sf::Color outlineColor = sf::Color::Transparent, float outlineThickness = 0.f) {
        if (radius <= 0.f) {
            sf::RectangleShape rect(size);
            rect.setPosition(position);
            rect.setFillColor(fillColor);
            rect.setOutlineColor(outlineColor);
            rect.setOutlineThickness(outlineThickness);
            window.draw(rect);
            return;
        }

        // Clamp radius to prevent overlapping corners
        if (radius > size.x / 2.f) radius = size.x / 2.f;
        if (radius > size.y / 2.f) radius = size.y / 2.f;

        auto drawFill = [&](sf::Vector2f pos, sf::Vector2f sz, sf::Color col) {
            // Horizontal bar
            sf::RectangleShape rectX(sf::Vector2f(sz.x - 2.f * radius, sz.y));
            rectX.setPosition(pos.x + radius, pos.y);
            rectX.setFillColor(col);
            
            // Vertical bar
            sf::RectangleShape rectY(sf::Vector2f(sz.x, sz.y - 2.f * radius));
            rectY.setPosition(pos.x, pos.y + radius);
            rectY.setFillColor(col);
            
            sf::CircleShape circ(radius);
            circ.setFillColor(col);
            
            window.draw(rectX);
            window.draw(rectY);
            
            // Top-left
            circ.setPosition(pos.x, pos.y);
            window.draw(circ);
            
            // Top-right
            circ.setPosition(pos.x + sz.x - 2.f * radius, pos.y);
            window.draw(circ);
            
            // Bottom-left
            circ.setPosition(pos.x, pos.y + sz.y - 2.f * radius);
            window.draw(circ);
            
            // Bottom-right
            circ.setPosition(pos.x + sz.x - 2.f * radius, pos.y + sz.y - 2.f * radius);
            window.draw(circ);
        };

        // If outline is requested, draw a slightly larger rounded rect in background
        if (outlineThickness > 0.f && outlineColor != sf::Color::Transparent) {
            drawFill(
                position - sf::Vector2f(outlineThickness, outlineThickness), 
                size + sf::Vector2f(outlineThickness * 2.f, outlineThickness * 2.f), 
                outlineColor
            );
        }

        // Draw filled rounded rectangle on top
        drawFill(position, size, fillColor);
    }

    // Helper function to draw an octagonal shape with optional border
    inline void drawOctagon(sf::RenderWindow& window, sf::Vector2f position, sf::Vector2f size, float cutSize, sf::Color fillColor, sf::Color outlineColor = sf::Color::Transparent, float outlineThickness = 0.f) {
        sf::ConvexShape octagon;
        octagon.setPointCount(8);

        float x = position.x;
        float y = position.y;
        float w = size.x;
        float h = size.y;
        float c = cutSize;

        // Define the 8 vertices of the octagon relative to the bounding box
        octagon.setPoint(0, sf::Vector2f(x + c, y));
        octagon.setPoint(1, sf::Vector2f(x + w - c, y));
        octagon.setPoint(2, sf::Vector2f(x + w, y + c));
        octagon.setPoint(3, sf::Vector2f(x + w, y + h - c));
        octagon.setPoint(4, sf::Vector2f(x + w - c, y + h));
        octagon.setPoint(5, sf::Vector2f(x + c, y + h));
        octagon.setPoint(6, sf::Vector2f(x, y + h - c));
        octagon.setPoint(7, sf::Vector2f(x, y + c));

        octagon.setFillColor(fillColor);
        if (outlineThickness > 0.f && outlineColor != sf::Color::Transparent) {
            octagon.setOutlineColor(outlineColor);
            octagon.setOutlineThickness(outlineThickness);
        }

        window.draw(octagon);
    }

    // Helper to draw a clean user silhouette icon
    inline void drawUserSilhouette(sf::RenderWindow& window, sf::Vector2f pos, sf::Color color) {
        // Head
        sf::CircleShape head(5.f);
        head.setFillColor(color);
        head.setPosition(pos.x + 5.f, pos.y);
        window.draw(head);

        // Torso
        sf::ConvexShape body;
        body.setPointCount(4);
        body.setPoint(0, sf::Vector2f(pos.x + 1.f, pos.y + 12.f));
        body.setPoint(1, sf::Vector2f(pos.x + 19.f, pos.y + 12.f));
        body.setPoint(2, sf::Vector2f(pos.x + 16.f, pos.y + 20.f));
        body.setPoint(3, sf::Vector2f(pos.x + 4.f, pos.y + 20.f));
        body.setFillColor(color);
        window.draw(body);
    }
}
