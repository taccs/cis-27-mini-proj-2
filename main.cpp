#include <iostream>
#include <cstdlib>
#include <ctime>
//  ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆
#include <string>
using namespace std;

/*

four classes: item, inventory, room, player

item 
    used for representing in game items
    each item object stores two private variables:
        id = char representing the type of item
        name = str representing the item's name
    
    each item object, upon creation, is given a char. 
    depending on the char will determine it's str name, 
    this uses getNameFromId(); defaulting to unknown
        k = key
        c = coin
        g = gem


    class functions:

        getId() returns the item's char id

        getName() returns the item's str name
        
        getNameFromId() 

inventory
    player's inventory; stores pointers to item objects
    size = amount of items currently being carried
    capacity = amount of items that can currently be stored

    starts with a capacity of 2 and a size of 0
    if size reaches capacity, the capacity is doubled and a new array is created
    the existing item pointers are transferred over

    copying inventory is not allowed to prevent two objects from 
    trying to delete the same memory


    class functions:

        addItem() adds an item to the array

        hasItem() checks if an item with a specified id exists

        removeItem() deletes the first item with the specified id

        display() lists items in the order they were picked up


player
    stores the player's current row and col, starting at (1,1)
    each player object has its own inventory


    class functions:

        move() takes the user's wasd input and a reference to the room
            calculates the new position
            checks if the new position is a wall
            if not, updates the player's position
            checks if an item exists at the new position
            if so, creates a new item object and adds it to inventory

        displayInventory() calls the inventory's display function

        hasItem() calls the inventory's hasItem function

room
    creates and stores the map using a dynamically allocated 2d array
    creates walls along the edges and randomly throughout the map

    contains a pointer to the player object, allowing the room
    to access the player's current position

    placeItem() counts available open spaces, excluding the player
        randomly selects one of those spaces
        places the item's char id at that position

    takeItem() checks the char at a specified row and col
        if it is a lowercase letter, replaces it with an empty space
        returns the item's id; otherwise returns 0

    draw() loops through the entire map
        if the position matches the player's coords, displays @
        otherwise displays the char stored in the map

*/



//  ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆
// item class-- docs above
class Item {

private:
    char id;
    string name;

public:
    Item(char itemId) {
        id = itemId;
        name = getNameFromId(id);
    }

    char getId() const {
        return id;
    }

    string getName() const {
        return name;
    }

    static string getNameFromId(char id) {
        switch (id) {
            case 'k': return "key";
            case 'c': return "coin";
            case 'g': return "gem";
            default: return "unknown"; 
        }
    }
};


//  ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆
class Inventory {

private:
    Item** items; // points to "Item" array
    int size;
    int capacity;

public:
    Inventory() {
        size = 0;
        capacity = 2;
        items = new Item*[capacity];
    }

    // prevents the inventory from being copied, ((((vv important i think)))) 
    Inventory(const Inventory&) = delete;
    Inventory& operator=(const Inventory&) = delete;

    // destructor
    ~Inventory() {
        for (int i = 0; i < size; i++) {
            delete items[i];
        }

        delete[] items;
    }

    //  ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆
    // adds item; if array is full, will expand 
    void addItem(Item* item) {
        if (size == capacity) {
            capacity *= 2;

            Item** newItems = new Item*[capacity];

            for (int i = 0; i < size; i++) {
                newItems[i] = items[i];
            }

            delete[] items;
            items = newItems;
        }

        items[size] = item;
        size++;
    }

    //  ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆
    // checks if the inventory contains an item
    bool hasItem(char id) const {
        for (int i = 0; i < size; i++) {
            if (items[i]->getId() == id) {
                return true;
            }
        }

        return false;
    }

    //  ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆
    // deletes an item and shifts remaining items over
    void removeItem(char id) {
        for (int i = 0; i < size; i++) {
            if (items[i]->getId() == id) {
                delete items[i];

                for (int j = i; j < size - 1; j++) {
                    items[j] = items[j + 1];
                }

                size--;
                return;
            }
        }
    }

    //  ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆
    // displays items in pickup order
    void display() const {
        cout << "Inventory: ";

        if (size == 0) {
            cout << "Empty";
        }

        for (int i = 0; i < size; i++) {
            cout << items[i]->getName() << " ";
        }

        cout << endl;
    }
};

// forward declaration
class Room;


class Player {

private:
    int row;
    int col;

    //  ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆
    Inventory inventory;

public:
    // player starting position
    Player() {
        row = 1;
        col = 1;
    }

    int getRow() const {
        return row;
    }

    int getCol() const {
        return col;
    }

    //  ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆
    void move(char key, Room& room);

    void displayInventory() const {
        inventory.display();
    }

    bool hasItem(char id) const {
        return inventory.hasItem(id);
    }
};

// builds out the map and what the player interacts with
class Room { 

private:
    char** map;
    int rows;
    int cols;

    //  ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆
    Player* player;

public:
    //  ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆
    Room(int r, int c, Player* p) {
        rows = r;
        cols = c;
        player = p;

        map = new char*[rows]; // dynamic memory

        for (int i = 0; i < rows; i++) {
            map[i] = new char[cols];

            for (int j = 0; j < cols; j++) {
                if (i == 0 || i == rows - 1 ||
                    j == 0 || j == cols - 1) {
                    map[i][j] = '#';
                } else if (rand() % 5 == 0) {
                    map[i][j] = '#';
                } else {
                    map[i][j] = ' ';
                }
            }
        }

        map[1][1] = ' ';
    }

    // destructor
    ~Room() {
        for (int i = 0; i < rows; i++) {
            delete[] map[i];
        }

        delete[] map;
    }

    // checks if the selected space is a wall
    bool isWall(int r, int c) const {
        return map[r][c] == '#';
    }

    //  ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆
    // randomly places an item on an open space
    void placeItem(Item* item) {
        int openSpaces = 0;

        for (int i = 1; i < rows - 1; i++) {
            for (int j = 1; j < cols - 1; j++) {
                if (map[i][j] == ' ' &&
                    !(i == player->getRow() &&
                      j == player->getCol())) {
                    openSpaces++;
                }
            }
        }

        if (openSpaces == 0) {
            return;
        }

        int selected = rand() % openSpaces;

        for (int i = 1; i < rows - 1; i++) {
            for (int j = 1; j < cols - 1; j++) {
                if (map[i][j] == ' ' &&
                    !(i == player->getRow() &&
                      j == player->getCol())) {

                    if (selected == 0) {
                        map[i][j] = item->getId();
                        return;
                    }

                    selected--;
                }
            }
        }
    }

    //  ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆
    // removes an item from the map and returns its id
    char takeItem(int r, int c) {
        char id = map[r][c];

        if (id >= 'a' && id <= 'z') {
            map[r][c] = ' ';
            return id;
        }

        return 0;
    }

    // changed: access the player's position through a pointer
    void draw() const {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (i == player->getRow() &&
                    j == player->getCol()) {
                    cout << '@';
                } else {
                    cout << map[i][j];
                }
            }

            cout << endl;
        }
    }
};


//  ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆
// movement function now defined outside Player
void Player::move(char key, Room& room) {
    int newRow = row;
    int newCol = col;

    // allows for wasd input
    switch (key) {
        case 'w': newRow--; break;
        case 'a': newCol--; break;
        case 's': newRow++; break;
        case 'd': newCol++; break;
        default: return;
    }

    // stops if hits wall
    if (!room.isWall(newRow, newCol)) {
        row = newRow;
        col = newCol;

        //  ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆ NEW ☆
        // checks for an item at the new position
        char id = room.takeItem(row, col);

        if (id != 0) {
            inventory.addItem(new Item(id));

            cout << "Picked up: "
                 << Item::getNameFromId(id) << endl;
        }
    }
}


int main() {
    srand(time(nullptr)); // rng for wall generation

    int rows, cols;

    cout << "Enter number of rows: ";
    cin >> rows;

    cout << "Enter number of columns: ";
    cin >> cols;

    if (rows < 3 || cols < 3) {
        cout << "Map must be at least 3 by 3." << endl;
        return 1;
    }

    Player player;
    Room room(rows, cols, &player);

    // creates and places items
    Item keyItem('k');
    Item coinItem('c');
    Item gemItem('g');

    room.placeItem(&keyItem);
    room.placeItem(&coinItem);
    room.placeItem(&gemItem);

    char key;

    room.draw();
    player.displayInventory();

    while (true) {
        cout << "Move (w/a/s/d) or quit (q): ";

        if (!(cin >> key) || key == 'q') {
            break;
        }

        player.move(key, room);

        room.draw();
        player.displayInventory();
    }

    return 0;
}