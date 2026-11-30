#include <SFML/Graphics.hpp>

#include "Histogram.hpp"
#include "TreeDictionary.hpp"
#include "HashDictionary.hpp"

#include <algorithm>
#include <charconv>
#include <cstddef>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <cmath>
#include <vector>

using Interval = Histogram::Interval;

using Count = std::size_t;

std::vector<Interval> GenerateIntervals(int min_age, int max_age, int step) {
    if (min_age < 0 || max_age <= min_age || step <= 0)
        throw std::invalid_argument("Generate Intervals(): invalid argument");

    std::vector<Interval> result;

    for (int i = min_age; i < max_age;) {
        int left = i;
        int right = i + std::min(step, max_age - i);
        result.push_back({left, right});

        i = right;
    }

    return result;
}

std::vector<Interval> InputIntervals() {
    std::vector<Interval> result;
    int count_intervals;
    std::cout << "Enter number of intervals: ";
    if (!(std::cin >> count_intervals) || count_intervals <= 0)
        throw std::invalid_argument("InputIntervals(): Invalid number of intervals");

    for (int i = 0, first, second; i < count_intervals; i++) {
        std::cout << "Interval " << i + 1 << ":";

        if (!(std::cin >> first >> second))
            throw std::invalid_argument("Invalid interval input");

        result.push_back({first, second});
    }

    return result;
}

std::vector<Interval> ChooseIntervals() {
    int mode;

    std::cout << "Choose interval configuration:\n" << "1. Default intervals\n" << "2. Uniform intervals\n" << "3. Custom intervals\n" << "Enter mode: ";

    if (!(std::cin >> mode))
        throw std::invalid_argument("Invalid mode");

    switch (mode) {
        case 1:
            return {
                {0, 18},
                {18, 25},
                {25, 40},
                {40, 60},
                {60, 100}
            };

        case 2: {
            int min_age, max_age, step;

            std::cout << "Enter min age, max age and step: ";

            if (!(std::cin >> min_age >> max_age >> step))
                throw std::invalid_argument("Invalid parameters");

            return GenerateIntervals(min_age, max_age, step);
        }

        case 3:
            return InputIntervals();

        default:
            throw std::invalid_argument("Unknown mode");
    }
}

size_t HashInterval(const Interval& interval) {
    return static_cast<std::size_t>(interval.first) * 31u + static_cast<std::size_t>(interval.second);
}

void DrawBar(sf::RenderWindow& window, float x, float y, float width, float height) {
    if (height <= 0.f)
        return;

    sf::RectangleShape bar({width, height});
    bar.setPosition({x, y});
    bar.setFillColor(sf::Color::Green);
    bar.setOutlineColor(sf::Color::Black);
    bar.setOutlineThickness(-1.f);
    window.draw(bar);
}

void DrawEdge(sf::RenderWindow& window, float x1, float y1, float x2, float y2, sf::Color color = sf::Color::Black) {
    sf::VertexArray line(sf::PrimitiveType::Lines, 2);
    line[0].position = {x1, y1};
    line[1].position = {x2, y2};
    line[0].color = color;
    line[1].color = color;
    window.draw(line);
}

void DrawText(sf::RenderWindow& window, const sf::Font& font, float x, float y, const std::string& value, unsigned int characterSize = 18, sf::Color color = sf::Color::Black) {
    sf::Text text(font, value, characterSize);
    text.setFillColor(color);

    const auto bounds = text.getLocalBounds();
    text.setOrigin({bounds.position.x + bounds.size.x / 2.f, bounds.position.y + bounds.size.y / 2.f});
    text.setPosition({x, y});
    window.draw(text);
}

std::size_t GetMaxCount(const Histogram& histogram) {
    std::size_t maxCount = 0;
    for (const auto& interval : histogram.GetIntervals()) {
        const auto count = static_cast<std::size_t>(histogram.GetCount(interval));
        maxCount = std::max(maxCount, count);
    }

    return maxCount;
}

void DrawHistogram(sf::RenderWindow& window, const sf::Font& font, const Histogram& histogram, const std::string& backend) {
    const float startX = 75.f;
    const float graphWidth = 690.f;
    const float graphHeight = 325.f;
    const float baseline = 440.f;
    const float topY = baseline - graphHeight;

    const auto& intervals = histogram.GetIntervals();
    DrawText(window, font, 400.f, 28.f, "Age Histogram", 28);
    DrawText(window, font, 400.f, 65.f, "Dictionary: " + backend, 18);

    if (intervals.empty()) {
        DrawText(window, font, 400.f, 260.f, "No intervals", 22);
        return;
    }

    const std::size_t axisMax = std::max<std::size_t>(4, GetMaxCount(histogram));
    const float slotWidth = graphWidth / static_cast<float>(intervals.size());
    const float barWidth = slotWidth * 0.72f;

    const unsigned int labelSize = static_cast<unsigned int>(std::clamp(slotWidth / 6.f, 10.f, 15.f));

    const size_t labelStep = static_cast<size_t>(std::max(1.f, std::ceil(60.f / slotWidth)));

    for (std::size_t i = 0; i <= 4; ++i) {
        const std::size_t tick = (axisMax / 4) * i + (axisMax % 4) * i / 4;
        const float y = baseline - graphHeight * static_cast<float>(static_cast<double>(tick) / axisMax);

        DrawEdge(window, startX, y, startX + graphWidth, y, sf::Color::Green);
        DrawText(window, font, startX - 30.f, y, std::to_string(tick), 14);
    }

    size_t total = 0;

    for (std::size_t i = 0; i < intervals.size(); ++i) {
        const auto& interval = intervals[i];
        const auto count = static_cast<std::size_t>(histogram.GetCount(interval));
        total += count;

        const float height = graphHeight * static_cast<float>(static_cast<double>(count) / axisMax);
        const float x = startX + static_cast<float>(i) * slotWidth + (slotWidth - barWidth) / 2.f;
        const float y = baseline - height;
        const float centerX = x + barWidth / 2.f;

        DrawBar(window, x, y, barWidth, height);
        if (i % labelStep == 0) {
            DrawText(window, font, centerX, y - 15.f,
                    std::to_string(count), labelSize);
        }

        const std::string label = "[" + std::to_string(interval.first) + ", " + std::to_string(interval.second) + ")";
        if (i % labelStep == 0) {
            DrawText(window, font, centerX, baseline + 21.f, label, labelSize);
        }
    }

    DrawEdge(window, startX, topY, startX, baseline);
    DrawEdge(window, startX, baseline, startX + graphWidth, baseline);

    DrawText(window, font, startX, topY - 28.f, "People", 14);
    DrawText(window, font, 400.f, 487.f, "Total: " + std::to_string(total), 18);
}

bool AddAgeToBoth(Histogram& treeHistogram, Histogram& hashHistogram, int age) {
    const bool treeAdded = treeHistogram.AddAge(age);
    const bool hashAdded = hashHistogram.AddAge(age);

    if (treeAdded != hashAdded)
        throw std::logic_error("Dictionaries produced different results");

    return treeAdded;
}


void PrintAges(const std::vector<int> &ages) {
    std::cout << "\nSource data (" << ages.size() << " elements):\n";

    for (int age : ages) 
        std::cout << age << ' ';

    std::cout << std::endl;
}

bool CompareHistograms(const Histogram &first, const Histogram &second) {
    if (first.GetTotalCount() != second.GetTotalCount())
        return false;
    if (first.GetIntervals() != second.GetIntervals())
        return false;
    for (const auto &interval : first.GetIntervals()) {
        if (first.GetCount(interval) != second.GetCount(interval))
            return false;
    }

    return true;
}

int main() 
{
    const std::vector<Interval> intervals = ChooseIntervals();
    TreeDictionary<Interval, Count> treeDictionary;
    HashDictionary<Interval, Count> hashDictionary(4, HashInterval);

    Histogram treeHistogram(intervals, treeDictionary);
    Histogram hashHistogram(intervals, hashDictionary);

    std::vector<int> ages = {5, 17, 18, 20, 24, 25, 30, 35, 39, 40, 55, 60, 75, 99};

    for (int age : ages)
        AddAgeToBoth(treeHistogram, hashHistogram, age);

    const Histogram* active = &treeHistogram;
    std::string backend = "AVL Tree";

    sf::RenderWindow window(sf::VideoMode({800, 600}), "Age Histogram", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(false);

    sf::Font font;
    if (!font.openFromFile("font.ttf") &&
        !font.openFromFile("/System/Library/Fonts/Supplemental/Arial.ttf")) {
        std::cerr << "Cannot load font. Put font.ttf next to the program.\n";
        return 1;
    }

    std::mt19937 generator(std::random_device{}());
    const auto& sortedIntervals = treeHistogram.GetIntervals();

    std::uniform_int_distribution<int> randomAge(sortedIntervals.front().first, sortedIntervals.back().second - 1);

    bool inputMode = false;
    std::string input;
    std::string message = std::to_string(treeHistogram.GetTotalCount()) + " example ages loaded";

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                break;
            }

            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                using Key = sf::Keyboard::Key;

                if (key->code == Key::Escape) {
                    if (inputMode) {
                        inputMode = false;
                        input.clear();
                        message = "Input cancelled";
                    } 
                    else {
                        window.close();
                        break;
                    }
                } 
                else if (inputMode) {
                    if (key->code == Key::Backspace && !input.empty()) {
                        input.pop_back();
                    } 
                    else if (key->code == Key::Enter) {
                        int age = 0;
                        const auto result = std::from_chars(
                            input.data(), input.data() + input.size(), age);

                        if (result.ec != std::errc{} ||
                            result.ptr != input.data() + input.size()) {
                            message = "Invalid age";
                        } 
                        else if (AddAgeToBoth(treeHistogram, hashHistogram, age)) {
                            message = "Added age: " + std::to_string(age);
                        } 
                        else {
                            ages.push_back(age);
                            if (AddAgeToBoth(treeHistogram, hashHistogram, age))
                                message = "Added age: " + std::to_string(age);
                            else
                                message = "Age is outside the intervals";
                        }

                        inputMode = false;
                        input.clear();
                    }
                } 
                else if (key->code == Key::I) {
                    inputMode = true;
                    input.clear();
                } 
                else if (key->code == Key::G) {
                    size_t added = 0;

                    for (int i = 0; i < 100; ++i) {
                        int age = randomAge(generator);
                        ages.push_back(age);

                        if (AddAgeToBoth(treeHistogram, hashHistogram, age)) {
                            added++;
                        }
                    }

                    message = "Added " + std::to_string(added) + " of 100 ages";
                } 
                else if (key->code == Key::R) {
                    treeHistogram.Reset();
                    hashHistogram.Reset();
                    message = "Histogram reset";
                    ages.clear();
                } 
                else if (key->code == Key::T) {
                    active = &treeHistogram;
                    backend = "AVL Tree";
                    message = "Switched to AVL Tree";
                } 
                else if (key->code == Key::H) {
                    active = &hashHistogram;
                    backend = "Hash Table";
                    message = "Switched to Hash Table";
                }
                else if (key->code == Key::D) {
                    PrintAges(ages);
                    message = "Source data printed to console";
                }
                else if (key->code == Key::C) {
                    if (CompareHistograms(treeHistogram, hashHistogram))
                        message = "Verification passed";
                    else
                        message = "Verification failed";
                }
            }

            if (const auto* text = event->getIf<sf::Event::TextEntered>()) {
                if (inputMode) {
                    const char32_t ch = text->unicode;
                    if ((ch >= U'0' && ch <= U'9') ||
                        (ch == U'-' && input.empty())) {
                        if (input.size() < 11)
                            input += static_cast<char>(ch);
                    }
                }
            }
        }

        if (!window.isOpen())
            break;

        window.clear(sf::Color::White);
        DrawHistogram(window, font, *active, backend);

        DrawText(window, font, 400.f, 530.f, "I: Add age   G: +100 random   R: Reset   T: AVL   H: Hash, D: Source, C: Check", 15);
        DrawText(window, font, 400.f, 565.f, inputMode ? "Enter age: " + input + "_" : message, 18, sf::Color::Blue);

        window.display();
    }

    return 0;
}
