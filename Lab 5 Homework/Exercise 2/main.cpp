#include <iostream>
#include <queue>
#include <vector>
#include <string>
#include <random>
#include <algorithm>
using namespace std;


// Convert card character to numeric rank for comparison
// 2-9 -> 2-9, T->10, J->11, Q->12, K->13, A->14
int cardRank(char c) {
    if (c >= '2' && c <= '9') return c - '0'; // characters '2'-'9' converted to numbers
    switch (c) {
        case 'T': return 10; // Ten
        case 'J': return 11; // Jack
        case 'Q': return 12; // Queen
        case 'K': return 13; // King
        case 'A': return 14; // Ace (highest)
        default: return 0;   // fallback for invalid card
    }
}

// Generate a shuffled deck of 52 cards and return two 26-card hands
void generateShuffledDecks(vector<char>& player1, vector<char>& player2) {
    // Create a full deck: 4 copies of each card (ignoring suits)
    vector<char> deck;
    char cards[] = {'2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K', 'A'};
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck.push_back(cards[j]);
        }
    }
    
    // Shuffle the deck using random engine
    random_device rd;
    mt19937 gen(rd());
    shuffle(deck.begin(), deck.end(), gen);
    
    // Deal 26 cards to each player
    player1.assign(deck.begin(), deck.begin() + 26);
    player2.assign(deck.begin() + 26, deck.end());
}


void playWarGame(vector<char> player1Cards, vector<char> player2Cards) {
    queue<int> player1, player2;  // each player's pile as a queue

    // Initialize players' queues from input vectors
    for (char c : player1Cards) player1.push(cardRank(c));
    for (char c : player2Cards) player2.push(cardRank(c));

    int turn = 0; // keep track of number of turns

    // Game loop: continues until a player wins or turn limit reached
    while (!player1.empty() && !player2.empty() && turn < 100000) { 
        turn++; // increment turn

        vector<int> table; // cards currently on the table
        int card1 = player1.front(); player1.pop(); // player 1 plays top card
        int card2 = player2.front(); player2.pop(); // player 2 plays top card
        table.push_back(card1); // add to table
        table.push_back(card2);

        // Handle "war" scenario if cards are equal
        while (card1 == card2) {
            cout << "War triggered on turn " << turn << "!\n";

            // Check if players have enough cards for war (3 face-down + 1 face-up)
            if (player1.size() < 4) {
                cout << "Player 1 does not have enough cards. Player 2 wins!\n";
                return;
            }
            if (player2.size() < 4) {
                cout << "Player 2 does not have enough cards. Player 1 wins!\n";
                return;
            }

            // Each player places 3 cards face-down and 1 face-up
            for (int i = 0; i < 3; i++) {
                table.push_back(player1.front()); player1.pop();
                table.push_back(player2.front()); player2.pop();
            }
            card1 = player1.front(); player1.pop(); // new face-up card for player 1
            card2 = player2.front(); player2.pop(); // new face-up card for player 2
            table.push_back(card1);
            table.push_back(card2);
        }

        // Determine winner of this turn and give all table cards to the winner
        if (card1 > card2) {
            for (int t : table) player1.push(t); // player 1 wins cards
        } else {
            for (int t : table) player2.push(t); // player 2 wins cards
        }
    }

    // Game ended, display results
    cout << "\nGame ended in " << turn << " turns.\n";
    if (player1.empty()) cout << "Player 2 wins!\n";
    else if (player2.empty()) cout << "Player 1 wins!\n";
    else cout << "Game limit reached (possible infinite loop).\n";
}

// Main function for the game
int main() {
    cout << "War Game Simulation \n";

    // Generate randomized card sequences for both players
    vector<char> player1, player2;
    generateShuffledDecks(player1, player2);
    
    cout << "Player 1 cards: "; // Shows player 1's card
    for (char c : player1) cout << c << " ";
    cout << "\nPlayer 2 cards: "; // shows player 2's card
    for (char c : player2) cout << c << " ";
    cout << "\n\n";

    cout << "Simulating War game:\n";
    playWarGame(player1, player2); // call the simulation function

    return 0;
}