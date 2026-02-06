#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstring>
#include <iomanip>
#include <cmath>
#include <climits>
#include <windows.h> // For console colors
#include <vector>
#include <chrono>
#include <thread>
#include <algorithm>
#include <queue>

using namespace std;

// Console Color Functions
void setConsoleColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

void resetConsoleColor() {
    setConsoleColor(7); // Default white color
}

// Utility function to trim whitespace and convert to lowercase
string trimAndLowercase(string str) {
    // Remove leading and trailing whitespace
    str.erase(0, str.find_first_not_of(" \t\n\r\f\v"));
    str.erase(str.find_last_not_of(" \t\n\r\f\v") + 1);
    
    // Convert to lowercase
    transform(str.begin(), str.end(), str.begin(), ::tolower);
    return str;
}

// Loading Animation
void showLoadingAnimation(const string& message, int duration = 2) {
    cout << message;
    for (int i = 0; i < 3; i++) {
        for (const char c : "...") {
            cout << c << flush;
            this_thread::sleep_for(chrono::milliseconds(300));
        }
        cout << "\b\b\b   \b\b\b";
    }
    cout << endl;
}

//-----------------------------------------------------------------------------------------------------
class Flight {
public:
    string origin;
    string destination;
    string travel_date;
    string flying_time;
    string landing_time;
    int ticket_price;
    string airline_name;

    Flight() {}

    Flight(string origin, string destination, string travel_date,
        string flying_time, string landing_time, int ticket_price,
        string airline_name) {
        this->origin = origin;
        this->destination = destination;
        this->travel_date = travel_date;
        this->flying_time = flying_time;
        this->landing_time = landing_time;
        this->ticket_price = ticket_price;
        this->airline_name = airline_name;
    }

    void displayFlightDetails() const {
        setConsoleColor(11); // Cyan
        cout << "==============================================================" << endl;
        cout << "= Flight Details                                             =" << endl;
        cout << "==============================================================" << endl;
        cout << "= Origin      : " << setw(43) << left << origin << "=" << endl;
        cout << "= Destination : " << setw(43) << left << destination << "=" << endl;
        cout << "= Date        : " << setw(43) << left << travel_date << "=" << endl;
        cout << "= Departure   : " << setw(43) << left << flying_time << "=" << endl;
        cout << "= Arrival     : " << setw(43) << left << landing_time << "=" << endl;
        cout << "= Price       : $" << setw(42) << left << ticket_price << "=" << endl;
        cout << "= Airline     : " << setw(43) << left << airline_name << "=" << endl;
        cout << "==============================================================" << endl;
        resetConsoleColor();
    }

    bool isSameDay(const string& date) const {
        return travel_date == date;
    }

    int getMinutesFromTime(const string& time) const {
        int hour, minute;
        sscanf(time.c_str(), "%d:%d", &hour, &minute);
        return hour * 60 + minute;
    }

    int getLandingMinutes() const {
        return getMinutesFromTime(landing_time);
    }

    int getFlyingMinutes() const {
        return getMinutesFromTime(flying_time);
    }

    int getFlightDuration() const {
        return abs(getLandingMinutes() - getFlyingMinutes());
    }

    static bool isLayoverValid(int landingMinutes, int nextFlightFlyingMinutes) {
        int layoverTime = nextFlightFlyingMinutes - landingMinutes;
        return layoverTime >= 30 && layoverTime <= 720; // 30 mins to 12 hours
    }
};

//-----------------------------------------------------------------------------------------------------
class Node {
public:
    Flight flightData;
    Node* next;
    
    Node() : next(nullptr) {}
    Node(Flight f) : flightData(f), next(nullptr) {}
};

//-----------------------------------------------------------------------------------------------------
class AdjList {
public:
    Node* head;

    AdjList() : head(nullptr) {}

    void insert(Flight flight) {
        Node* temp = new Node(flight);
        if (!head) {
            head = temp;
        } else {
            Node* curr = head;
            while (curr->next) {
                curr = curr->next;
            }
            curr->next = temp;
        }
    }

    void print() const {
        Node* temp = head;
        while (temp) {
            temp->flightData.displayFlightDetails();
            temp = temp->next;
        }
    }

    bool isEmpty() const {
        return head == nullptr;
    }
};

//-----------------------------------------------------------------------------------------------------
class Hotel {
public:
    string city;
    int price_per_day;

    Hotel() {}
    Hotel(string city, int price_per_day) : city(city), price_per_day(price_per_day) {}

    void displayHotelDetails() const {
        setConsoleColor(14); // Yellow
        cout << "==============================================" << endl;
        cout << "= Hotel Information                          =" << endl;
        cout << "==============================================" << endl;
        cout << "= City: " << setw(35) << left << city << "=" << endl;
        cout << "= Price per Day: $" << setw(27) << left << price_per_day << "=" << endl;
        cout << "==============================================" << endl;
        resetConsoleColor();
    }
};

//-----------------------------------------------------------------------------------------------------
class Graph {
public:
    int maxVertices;
    AdjList* adjLists;
    Hotel* hotels;
    int hotelCount;
    string* cityNames;

    Graph(int size) : maxVertices(size), hotelCount(0) {
        adjLists = new AdjList[size];
        hotels = new Hotel[size];
        cityNames = new string[size];
    }

    ~Graph() {
        delete[] adjLists;
        delete[] hotels;
        delete[] cityNames;
    }

    void addHotel(string city, int price_per_day) {
        if (hotelCount >= maxVertices) {
            setConsoleColor(12); // Red
            cout << "Error: Maximum number of cities reached." << endl;
            resetConsoleColor();
            return;
        }
        cityNames[hotelCount] = city;
        hotels[hotelCount++] = Hotel(city, price_per_day);
    }

    int findCityIndex(const string& name) const {
        string searchCity = trimAndLowercase(name);
        for (int i = 0; i < hotelCount; i++) {
            if (trimAndLowercase(cityNames[i]) == searchCity) {
                return i;
            }
        }
        return -1;
    }

    void insertFlight(int originIndex, int destinationIndex, Flight flight) {
        if (originIndex < 0 || destinationIndex < 0 || 
            originIndex >= maxVertices || destinationIndex >= maxVertices) {
            setConsoleColor(12); // Red
            cout << "Error: Invalid city indices for flight from " << flight.origin << " to " << flight.destination << endl;
            resetConsoleColor();
            return;
        }
        adjLists[originIndex].insert(flight);
    }

    void showGraph() const {
        // Retained for backward compatibility but delegates to showRoutes()
        showRoutes();
    }

    // NEW: show only flight routes without hotel information
    void showRoutes() const {
        setConsoleColor(10); // Green
        cout << "\n==============================================================" << endl;
        cout << "=                    Flight Network Routes                   =" << endl;
        cout << "==============================================================" << endl;
        resetConsoleColor();

        for (int i = 0; i < hotelCount; ++i) {
            cout << "\nFlights from " << cityNames[i] << ":" << endl;
            if (adjLists[i].isEmpty()) {
                cout << "(No flights available)" << endl;
            } else {
                adjLists[i].print();
            }
        }
    }

    // NEW: show only hotel information
    void showHotels() const {
        for (int i = 0; i < hotelCount; ++i) {
            hotels[i].displayHotelDetails();
        }
    }

    // Debug function to show loaded cities (now user-facing)
    void showAvailableCities() const {
        setConsoleColor(13); // Purple
        cout << "\nAvailable Cities:" << endl;
        for (int i = 0; i < hotelCount; i++) {
            cout << i << ". " << cityNames[i] << endl;
        }
        resetConsoleColor();
    }

    // Backward compatibility alias
    void showLoadedCities() const { showAvailableCities(); }

    // CORRECTED: Fixed searchFlightOptions function
    vector<Flight> searchFlightOptions(const string& start, const string& end, const string& date) {
        vector<Flight> availableFlights;
        int originIndex = findCityIndex(start);
        int destIndex = findCityIndex(end);

        if (originIndex == -1) {
            setConsoleColor(12); // Red
            cout << "\nError: Origin city '" << start << "' not found in network." << endl;
            cout << "Available cities are:" << endl;
            for (int i = 0; i < hotelCount; i++) {
                cout << "- " << cityNames[i] << endl;
            }
            resetConsoleColor();
            return availableFlights;
        }

        if (destIndex == -1) {
            setConsoleColor(12); // Red
            cout << "\nError: Destination city '" << end << "' not found in network." << endl;
            cout << "Available cities are:" << endl;
            for (int i = 0; i < hotelCount; i++) {
                cout << "- " << cityNames[i] << endl;
            }
            resetConsoleColor();
            return availableFlights;
        }

        showLoadingAnimation("Searching for flights");

        // Check direct flights first
        Node* currentFlight = adjLists[originIndex].head;
        while (currentFlight) {
            // FIXED: Properly compare destination and date
            if (trimAndLowercase(currentFlight->flightData.destination) == trimAndLowercase(end) && 
                currentFlight->flightData.travel_date == date) {
                availableFlights.push_back(currentFlight->flightData);
            }
            currentFlight = currentFlight->next;
        }

        // If no direct flights found, look for connecting flights
        if (availableFlights.empty()) {
            cout << "\nNo direct flights found. Searching for connecting flights..." << endl;
            vector<pair<Flight, Flight>> connectingFlights = findConnectingFlights(start, end, date);
            
            if (!connectingFlights.empty()) {
                setConsoleColor(14); // Yellow
                cout << "\nFound " << connectingFlights.size() << " connecting flight option(s):" << endl;
                resetConsoleColor();
                
                for (size_t i = 0; i < connectingFlights.size(); i++) {
                    cout << "\nConnecting Flight Option " << (i + 1) << ":" << endl;
                    cout << "First leg:" << endl;
                    connectingFlights[i].first.displayFlightDetails();
                    cout << "Second leg:" << endl;
                    connectingFlights[i].second.displayFlightDetails();
                    
                    // Calculate layover time
                    int layoverTime = connectingFlights[i].second.getFlyingMinutes() - 
                                    connectingFlights[i].first.getLandingMinutes();
                    cout << "Layover time: " << layoverTime << " minutes" << endl;
                    
                    // For booking purposes, we'll add both flights as separate entries
                    availableFlights.push_back(connectingFlights[i].first);
                }
            }
        }

        return availableFlights;
    }

    void searchFlight(const string& start, const string& end, const string& date) {
        vector<Flight> flights = searchFlightOptions(start, end, date);
        
        if (flights.empty()) {
            setConsoleColor(14); // Yellow
            cout << "\nNo flights available for the specified route and date." << endl;
            resetConsoleColor();
        } else {
            setConsoleColor(10); // Green
            cout << "\nAvailable flights found:" << endl;
            resetConsoleColor();
            for (size_t i = 0; i < flights.size(); i++) {
                cout << "\nFlight " << (i + 1) << ":" << endl;
                flights[i].displayFlightDetails();
            }
        }
    }

    // CORRECTED: Completely rewritten bookFlight function
    bool bookFlight(const string& start, const string& end, const string& date) {
        vector<Flight> flights = searchFlightOptions(start, end, date);
        
        if (flights.empty()) {
            setConsoleColor(12); // Red
            cout << "\nSorry, no flights available for the specified route and date." << endl;
            cout << "Please try a different date or route." << endl;
            resetConsoleColor();
            return false;
        }

        // Display available flights for booking
        setConsoleColor(10); // Green
        cout << "\n============================================================" << endl;
        cout << "=                    Available Flights                       =" << endl;
        cout << "===============================================================" << endl;
        resetConsoleColor();

        for (size_t i = 0; i < flights.size(); i++) {
            cout << "\nOption " << (i + 1) << ":" << endl;
            flights[i].displayFlightDetails();
        }

        // Get user's choice
        int choice = 0;
        bool validChoice = false;
        
        while (!validChoice) {
            cout << "\nEnter your choice (1-" << flights.size() << ") or 0 to cancel: ";
            
            // Clear input buffer and handle invalid input
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(10000, '\n');
                setConsoleColor(12); // Red
                cout << "Invalid input! Please enter a number." << endl;
                resetConsoleColor();
                continue;
            }
            
            if (choice == 0) {
                setConsoleColor(14); // Yellow
                cout << "Booking cancelled by user." << endl;
                resetConsoleColor();
                return false;
            }
            
            if (choice >= 1 && choice <= static_cast<int>(flights.size())) {
                validChoice = true;
            } else {
                setConsoleColor(12); // Red
                cout << "Invalid choice! Please select a number between 1 and " << flights.size() << "." << endl;
                resetConsoleColor();
            }
        }

        // Process the booking
        Flight selectedFlight = flights[choice - 1];
        
        // Display booking confirmation
        setConsoleColor(10); // Green
        cout << "\n=============================================================" << endl;
        cout << "=                    Booking Confirmation                     =" << endl;
        cout << "===============================================================" << endl;
        cout << "\nYou have selected:" << endl;
        selectedFlight.displayFlightDetails();
        
        // Ask for final confirmation
        char confirm;
        cout << "\nConfirm booking? (y/n): ";
        cin >> confirm;
        
        if (confirm == 'y' || confirm == 'Y') {
            // Generate booking reference
            srand(time(nullptr));
            int bookingRef = rand() % 9000 + 1000; // Generate 4-digit number
            
            cout << "\n BOOKING SUCCESSFUL! " << endl;
            cout << "========================================" << endl;
            cout << "Booking Reference: FLT" << bookingRef << endl;
            cout << "Flight: " << selectedFlight.origin << " → " << selectedFlight.destination << endl;
            cout << "Date: " << selectedFlight.travel_date << endl;
            cout << "Departure: " << selectedFlight.flying_time << endl;
            cout << "Arrival: " << selectedFlight.landing_time << endl;
            cout << "Total Cost: $" << selectedFlight.ticket_price << endl;
            cout << "Airline: " << selectedFlight.airline_name << endl;
            cout << "=========================================" << endl;
            cout << "Please save your booking reference for future use." << endl;
            resetConsoleColor();
            return true;
        } else {
            setConsoleColor(14); // Yellow
            cout << "Booking cancelled." << endl;
            resetConsoleColor();
            return false;
        }
    }

    // ------------------------------------------------------------------
    // Find cheapest path (by ticket price) using Dijkstra's algorithm
    bool findCheapestPath(const string& startCity, const string& endCity) const {
        int startIdx = findCityIndex(startCity);
        int endIdx   = findCityIndex(endCity);

        if (startIdx == -1 || endIdx == -1) {
            setConsoleColor(12);
            cout << "\nError: One or both cities not found in the network." << endl;
            resetConsoleColor();
            return false;
        }

        const int INF = INT_MAX / 2;
        vector<int> dist(hotelCount, INF);
        vector<int> parent(hotelCount, -1);

        using P = pair<int,int>; // {cost, index}
        priority_queue<P, vector<P>, greater<P>> pq;

        dist[startIdx] = 0;
        pq.push({0, startIdx});

        while (!pq.empty()) {
            auto [cost,u] = pq.top(); pq.pop();
            if (cost != dist[u]) continue; // stale entry
            if (u == endIdx) break;

            Node* cur = adjLists[u].head;
            while (cur) {
                int v = findCityIndex(cur->flightData.destination);
                if (v != -1) {
                    int w = cur->flightData.ticket_price; // weight = price
                    if (dist[u] + w < dist[v]) {
                        dist[v] = dist[u] + w;
                        parent[v] = u;
                        pq.push({dist[v], v});
                    }
                }
                cur = cur->next;
            }
        }

        if (dist[endIdx] == INF) {
            setConsoleColor(12);
            cout << "\nNo route found between " << startCity << " and " << endCity << "." << endl;
            resetConsoleColor();
            return false;
        }

        // Reconstruct path
        vector<int> path;
        for (int v = endIdx; v != -1; v = parent[v]) path.push_back(v);
        reverse(path.begin(), path.end());

        setConsoleColor(10);
        cout << "\nCheapest route (by total ticket price):" << endl;
        resetConsoleColor();
        for (size_t i = 0; i < path.size(); ++i) {
            cout << cityNames[path[i]];
            if (i + 1 < path.size()) cout << "  →  ";
        }
        cout << "\nTotal estimated cost: $" << dist[endIdx] << endl;
        return true;
    }

private:
    // CORRECTED: Improved connecting flights function
    vector<pair<Flight, Flight>> findConnectingFlights(const string& start, const string& end, const string& date) {
        vector<pair<Flight, Flight>> connections;
        int originIndex = findCityIndex(start);

        if (originIndex == -1) return connections;

        Node* firstLeg = adjLists[originIndex].head;
        while (firstLeg) {
            if (firstLeg->flightData.travel_date == date) {
                // Find the layover city
                int layoverIndex = findCityIndex(firstLeg->flightData.destination);
                if (layoverIndex != -1 && layoverIndex != findCityIndex(end)) {
                    // Look for second leg from layover city
                    Node* secondLeg = adjLists[layoverIndex].head;
                    while (secondLeg) {
                        if (trimAndLowercase(secondLeg->flightData.destination) == trimAndLowercase(end) && 
                            secondLeg->flightData.travel_date == date &&
                            Flight::isLayoverValid(firstLeg->flightData.getLandingMinutes(),
                                                 secondLeg->flightData.getFlyingMinutes())) {
                            connections.push_back(make_pair(firstLeg->flightData, secondLeg->flightData));
                        }
                        secondLeg = secondLeg->next;
                    }
                }
            }
            firstLeg = firstLeg->next;
        }
        return connections;
    }
};

//-----------------------------------------------------------------------------------------------------
class Queue {
private:
    Node* front;
    Node* rear;
    int numItems;

public:
    Queue() : front(nullptr), rear(nullptr), numItems(0) {}

    ~Queue() {
        clear();
    }

    bool isEmpty() const {
        return numItems == 0;
    }

    void enqueue(Flight flight) {
        Node* temp = new Node(flight);
        if (isEmpty()) {
            front = rear = temp;
        } else {
            rear->next = temp;
            rear = temp;
        }
        numItems++;
    }

    void dequeue() {
        if (isEmpty()) {
            setConsoleColor(12); // Red
            cout << "Error: Queue is empty" << endl;
            resetConsoleColor();
            return;
        }
        Node* temp = front;
        front = front->next;
        delete temp;
        numItems--;
        if (front == nullptr) {
            rear = nullptr;
        }
    }

    void clear() {
        while (!isEmpty()) {
            dequeue();
        }
    }

    Node* getFront() const {
        return front;
    }

    int size() const {
        return numItems;
    }

    void displayQueue() const {
        if (isEmpty()) {
            setConsoleColor(14); // Yellow
            cout << "Queue is empty" << endl;
            resetConsoleColor();
            return;
        }

        Node* temp = front;
        while (temp) {
            temp->flightData.displayFlightDetails();
            temp = temp->next;
        }
    }
};

//-----------------------------------------------------------------------------------------------------
// Utility Functions
void displayMenu() {
    setConsoleColor(11); // Cyan
    cout << "\n=============================================================" << endl;
    cout << "=              Flight Management System Menu                  =" << endl;
    cout << "==============================================================" << endl;
    cout << "=  1. Search Flights                                          =" << endl;
    cout << "=  2. Book a Flight                                          =" << endl;
    cout << "=  3. View All Routes                                        =" << endl;
    cout << "=  4. View Hotel Information                                 =" << endl;
    cout << "=  5. Find Cheapest Route                                    =" << endl;
    cout << "=  6. Play Flight Trivia                                     =" << endl;
    cout << "=  7. Currency Converter                                     =" << endl;
    cout << "=  8. View Available Cities                                  " << endl;
    cout << "=  9. Exit                                                   =" << endl;
    cout << "==============================================================" << endl;
    resetConsoleColor();
}

void displayHeader() {
    system("cls"); // Clear screen
    setConsoleColor(10); // Green
    cout << "\n=============================================================" << endl;
    cout << "=                                                            =" << endl;
    cout << "=             Welcome to SkyNAV Flight Manager               =" << endl;
    cout << "=                                                            =" << endl;
    cout << "==============================================================" << endl;
    resetConsoleColor();
}

void playFlightTrivia() {
    vector<pair<string, vector<string>>> questions = {
        {"Which airline is known for its 'Fly Emirates' slogan?",
         {"Emirates", "Qatar Airways", "Air India", "American Airlines"}},
        {"Which city is known as the 'Big Apple'?",
         {"London", "Paris", "New York", "Tokyo"}},
        {"What is the capital city of Japan?",
         {"Beijing", "Seoul", "Tokyo", "Bangkok"}}
    };
    vector<int> answers = {0, 2, 2}; // 0-based index of correct answers
    int score = 0;

    setConsoleColor(13); // Purple
    cout << "\n============================================================" << endl;
    cout << "=                    Flight Trivia Game                      =" << endl;
    cout << "==============================================================" << endl;
    resetConsoleColor();

    for (size_t i = 0; i < questions.size(); i++) {
        cout << "\nQuestion " << (i + 1) << ": " << questions[i].first << endl;
        for (size_t j = 0; j < questions[i].second.size(); j++) {
            cout << static_cast<char>('a' + j) << ") " << questions[i].second[j] << endl;
        }

        char answer;
        cout << "\nYour answer (a/b/c/d): ";
        cin >> answer;
        
        if (answer - 'a' == answers[i] || answer - 'A' == answers[i]) {
            setConsoleColor(10); // Green
            cout << "Correct! Well done! ✓" << endl;
            resetConsoleColor();
            score++;
        } else {
            setConsoleColor(12); // Red
            cout << "Wrong! The correct answer was: " << questions[i].second[answers[i]] << " ✗" << endl;
            resetConsoleColor();
        }
    }

    setConsoleColor(14); // Yellow
    cout << "\nFinal Score: " << score << "/" << questions.size() << endl;
    if (score == questions.size()) {
        cout << "Perfect score! You're a travel expert! 🌟" << endl;
    } else if (score >= questions.size() / 2) {
        cout << "Good job! Keep learning! 👍" << endl;
    } else {
        cout << "Better luck next time! ✈" << endl;
    }
    resetConsoleColor();
}

// Add Currency Converter utility if not present
#ifndef CURRENCY_CONVERTER_ADDED
#define CURRENCY_CONVERTER_ADDED
void currencyConverter() {
    setConsoleColor(14);
    cout << "\n=============================================================" << endl;
    cout << "=                    Currency Converter                       =" << endl;
    cout << "===============================================================" << endl;

    double usdToPkr = 278.50; // approximate rate
    double amount;
    int choice;

    cout << "1. USD to PKR" << endl;
    cout << "2. PKR to USD" << endl;
    cout << "Enter choice (1 or 2): ";
    cin >> choice;

    cout << "Enter amount: ";
    cin >> amount;

    cout << fixed << setprecision(2);
    if (choice == 1) {
        cout << "$" << amount << " = PKR " << amount * usdToPkr << endl;
    } else if (choice == 2) {
        cout << "PKR " << amount << " = $" << amount / usdToPkr << endl;
    } else {
        cout << "Invalid choice!" << endl;
    }
    resetConsoleColor();
}
#endif

//-----------------------------------------------------------------------------------------------------
int main() {
    // Initialize flight data
    const int MAX_CITIES = 11;
    const int MAX_FLIGHTS = 105;
    
    Graph flightNetwork(MAX_CITIES);
    Queue flightQueue;

    // Load data from files
    ifstream flightFile("Flights.txt");
    ifstream hotelFile("HotelCharges_perday.txt");

    if (!flightFile || !hotelFile) {
        setConsoleColor(12); // Red
        cout << "Error: Unable to open data files!" << endl;
        cout << "Make sure 'Flights.txt' and 'HotelCharges_perday.txt' exist in the program directory." << endl;
        resetConsoleColor();
        return 1;
    }

    // Load hotel data first
    string city;
    int price;
    cout << "Loading hotel data..." << endl;
    while (hotelFile >> city >> price) {
        flightNetwork.addHotel(city, price);
        cout << "Loaded hotel: " << city << " - $" << price << "/day" << endl;
    }
    hotelFile.close();

    // Load flight data
    string origin, destination, date, departTime, arrivalTime, airline;
    int ticketPrice;
    int flightCount = 0;
    
    cout << "\nLoading flight data..." << endl;
    while (flightFile >> origin >> destination >> date >> departTime >> 
           arrivalTime >> ticketPrice >> airline) {
        Flight flight(origin, destination, date, departTime, arrivalTime, ticketPrice, airline);
        int originIndex = flightNetwork.findCityIndex(origin);
        int destIndex = flightNetwork.findCityIndex(destination);
        
        if (originIndex != -1 && destIndex != -1) {
            flightNetwork.insertFlight(originIndex, destIndex, flight);
            flightQueue.enqueue(flight);
            flightCount++;
            cout << "Loaded flight: " << origin << " -> " << destination << " on " << date << endl;
        } else {
            cout << "Warning: Could not load flight from " << origin << " to " << destination 
                 << " (cities not found in hotel data)" << endl;
        }
    }
    flightFile.close();

    cout << "\nData loading complete!" << endl;
    cout << "Loaded " << flightNetwork.hotelCount << " cities and " << flightCount << " flights." << endl;
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();

    bool running = true;
    while (running) {
        displayHeader();
        displayMenu();

        int choice;
        cout << "\nEnter your choice (1-9): ";
        cin >> choice;

        string start, end, date;

        switch (choice) {
            case 1: // Search Flights
                cout << "\nEnter departure city: ";
                cin >> start;
                cout << "Enter destination city: ";
                cin >> end;
                cout << "Enter travel date (DD/MM/YYYY): ";
                cin >> date;
                flightNetwork.searchFlight(start, end, date);
                break;

            case 2: // Book Flight
                cout << "\nEnter departure city: ";
                cin >> start;
                cout << "Enter destination city: ";
                cin >> end;
                cout << "Enter travel date (DD/MM/YYYY): ";
                cin >> date;
                if (flightNetwork.bookFlight(start, end, date)) {
                    cout << "\nBooking process completed successfully!" << endl;
                } else {
                    cout << "\nBooking process was cancelled or failed." << endl;
                }
                break;

            case 3: // View All Routes
                flightNetwork.showRoutes();
                break;

            case 4: // View Hotel Information
                flightNetwork.showHotels();
                break;

            case 5: // Find Cheapest Route
                {
                    string sCity, dCity;
                    cout << "\nEnter source city: ";
                    cin >> sCity;
                    cout << "Enter destination city: ";
                    cin >> dCity;
                    flightNetwork.findCheapestPath(sCity, dCity);
                }
                break;

            case 6: // Play Flight Trivia
                playFlightTrivia();
                break;

            case 7: // Currency Converter
                currencyConverter();
                break;

            case 8: // View Available Cities
                flightNetwork.showAvailableCities();
                break;

            case 9: // Exit
                running = false;
                setConsoleColor(10); // Green
                cout << "\nThank you for using SkyNAV Flight Manager! Goodbye! ✈" << endl;
                resetConsoleColor();
                break;

            default:
                setConsoleColor(12); // Red
                cout << "\nInvalid choice! Please try again." << endl;
                resetConsoleColor();

        }

        if (running) {
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
        }
    }

    return 0;
}