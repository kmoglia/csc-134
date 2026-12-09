#include <iostream>
using namespace std;

/*
CSC 134
M6HW1 - Project Prototype (Gold)
Katherine Moglia
12/8/2026
Built off my M5LAB1 Choose Your Own Adventure.
The player explores an old house to find the Miller fortune
hidden in the attic. The attic door is locked, so they have to
find the flashlight, use it to search the dark basement, and
grab the brass key to get in.
*/

// Global variables - the player's inventory
// (these need to be seen by every room function)
bool has_flashlight = false;
bool has_brass_key = false;

// Function Prototypes
int get_choice(int max_choice);
void front_yard();
void front_door();
void backyard();
void shed();
void kitchen();
void basement();
void upstairs();
void attic();
void go_home();
void game_over();

int main() {
  cout << "M6HW1 - The Miller House" << endl;
  // start the game in the front yard
  front_yard();
  // when we return here, the game is over
  cout << endl;
  cout << "Thanks for playing!" << endl;
  return 0; // finished with no errors
}

// FUNCTION DEFINITIONS

// asks the player to pick 1 through max_choice
// keeps asking until they type a valid number
int get_choice(int max_choice) {
  int choice;
  cout << "Choose: ";
  cin >> choice;
  while (cin.fail() || choice < 1 || choice > max_choice) {
    cout << "That's not a valid choice, please try again." << endl;
    cin.clear(); // reset cin if they typed a letter
    cin.ignore(1000, '\n'); // clear the user input
    cout << "Choose: ";
    cin >> choice;
  }
  return choice;
}

// ROOM 1 - the front yard (start of the game)
// the neighbor NPC explains the point of the game here
void front_yard() {
  cout << endl;
  cout << "--- FRONT YARD ---" << endl;
  cout << "You're standing in front of the old Miller house." << endl;
  cout << "An old man is leaning on the fence next door." << endl;
  cout << "Do you:" << endl;
  cout << "1. Talk to the old man" << endl;
  cout << "2. Try the front door" << endl;
  cout << "3. Sneak around back" << endl;
  cout << "4. Forget it, and go home" << endl;
  int choice = get_choice(4);
  if (1 == choice) {
    cout << endl;
    cout << "Old man: \"Mrs. Miller hid her whole life savings up in that" << endl;
    cout << "attic before she passed. Problem is she kept the attic locked" << endl;
    cout << "and nobody ever found the key. I always figured it was down in" << endl;
    cout << "the basement somewhere, but it's pitch black down there.\"" << endl;
    cout << "Old man: \"Find the key, get in the attic, and it's all yours.\"" << endl;
    front_yard();
  } else if (2 == choice) {
    front_door();
  } else if (3 == choice) {
    backyard();
  } else if (4 == choice) {
    go_home();
  }
}

void front_door() {
  cout << endl;
  cout << "--- FRONT DOOR ---" << endl;
  cout << "The front door is locked up tight." << endl;
  cout << "There's a faded sign nailed to it:" << endl;
  cout << "  \"KEEP OUT - ATTIC IS LOCKED - NOTHING UP THERE FOR YOU\"" << endl;
  cout << "Do you:" << endl;
  cout << "1. Go back to the front yard" << endl;
  cout << "2. Sneak around back" << endl;
  int choice = get_choice(2);
  if (1 == choice) {
    front_yard();
  } else if (2 == choice) {
    backyard();
  }
}

// ROOM 2 - the backyard
void backyard() {
  cout << endl;
  cout << "--- BACKYARD ---" << endl;
  cout << "The back door is boarded up, but there's a window" << endl;
  cout << "cracked open and an old shed out in the yard." << endl;
  cout << "Do you:" << endl;
  cout << "1. Climb in through the window" << endl;
  cout << "2. Check out the shed" << endl;
  cout << "3. Go back to the front yard" << endl;
  int choice = get_choice(3);
  if (1 == choice) {
    kitchen();
  } else if (2 == choice) {
    shed();
  } else if (3 == choice) {
    front_yard();
  }
}

// ROOM 3 - the shed (pick up the flashlight here)
void shed() {
  cout << endl;
  cout << "--- SHED ---" << endl;
  cout << "You pull the shed door open. There's a rusty lawnmower in here." << endl;
  if (!has_flashlight) {
    cout << "A flashlight is sitting on the shelf." << endl;
    cout << "Do you:" << endl;
    cout << "1. Take the flashlight" << endl;
    cout << "2. Go back to the backyard" << endl;
    int choice = get_choice(2);
    if (1 == choice) {
      has_flashlight = true;
      cout << "You click it on. It still works!" << endl;
      cout << "** You picked up the FLASHLIGHT **" << endl;
      shed();
    } else if (2 == choice) {
      backyard();
    }
  } else {
    cout << "There's nothing else useful in here." << endl;
    cout << "Do you:" << endl;
    cout << "1. Go back to the backyard" << endl;
    get_choice(1);
    backyard();
  }
}

// ROOM 4 - the kitchen (middle of the house)
void kitchen() {
  cout << endl;
  cout << "--- KITCHEN ---" << endl;
  cout << "You're standing in a dusty kitchen. There's a staircase" << endl;
  cout << "going up, and a door that leads down to the basement." << endl;
  cout << "Do you:" << endl;
  cout << "1. Go upstairs" << endl;
  cout << "2. Go down to the basement" << endl;
  cout << "3. Climb back out the window" << endl;
  int choice = get_choice(3);
  if (1 == choice) {
    upstairs();
  } else if (2 == choice) {
    basement();
  } else if (3 == choice) {
    backyard();
  }
}

// ROOM 5 - the basement (need the flashlight to find the key)
void basement() {
  cout << endl;
  cout << "--- BASEMENT ---" << endl;
  if (!has_flashlight) {
    cout << "It's pitch black down here. You can't see a thing." << endl;
    cout << "You bump into something and decide to head back up." << endl;
    kitchen();
    return;
  }
  cout << "You shine the flashlight around. There's a workbench" << endl;
  cout << "and a big wooden crate in the corner." << endl;
  if (!has_brass_key) {
    cout << "Something shiny is on the workbench." << endl;
  }
  cout << "Do you:" << endl;
  cout << "1. Check the workbench" << endl;
  cout << "2. Open the crate" << endl;
  cout << "3. Go back up to the kitchen" << endl;
  int choice = get_choice(3);
  if (1 == choice) {
    if (!has_brass_key) {
      has_brass_key = true;
      cout << "It's a small brass key with a tag that says \"ATTIC\"." << endl;
      cout << "** You picked up the BRASS KEY **" << endl;
    } else {
      cout << "Just some old tools. Nothing else here." << endl;
    }
    basement();
  } else if (2 == choice) {
    cout << "You pry the lid off the crate..." << endl;
    cout << "It's full of rats, and they all come pouring out at you!" << endl;
    game_over();
  } else if (3 == choice) {
    kitchen();
  }
}

// ROOM 6 - upstairs hallway (the locked attic door is here)
void upstairs() {
  cout << endl;
  cout << "--- UPSTAIRS HALLWAY ---" << endl;
  cout << "You head up the stairs. Every step creaks." << endl;
  cout << "At the end of the hall there's a small door with a padlock on it." << endl;
  cout << "Do you:" << endl;
  cout << "1. Try the attic door" << endl;
  cout << "2. Go back down to the kitchen" << endl;
  int choice = get_choice(2);
  if (1 == choice) {
    if (has_brass_key) {
      cout << "You use the brass key. The padlock clicks open!" << endl;
      attic();
    } else {
      cout << "It's locked. You need a key." << endl;
      upstairs();
    }
  } else if (2 == choice) {
    kitchen();
  }
}

// ROOM 7 - the attic (winning ending)
void attic() {
  cout << endl;
  cout << "--- ATTIC ---" << endl;
  cout << "You climb up into the attic. In the corner there's an old trunk." << endl;
  cout << "You open it and it's full of gold coins." << endl;
  cout << "You found the Miller fortune. You win!" << endl;
  cout << "THE END" << endl;
}

// ENDINGS

void go_home() {
  cout << endl;
  cout << "You decide the house isn't worth it and walk home." << endl;
  cout << "You never find out what was inside." << endl;
  cout << "THE END" << endl;
}

void game_over() {
  cout << endl;
  cout << "You run for the stairs but trip in the dark and drop the flashlight." << endl;
  cout << "GAME OVER" << endl;
}
