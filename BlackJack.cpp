// BlackJack
#include <iostream>

void inputValidation(int &bet) //Input validation function.
{
    while (std::cin.fail() || std::cin.peek() != '\n')
    {
        std::cin.clear();
        std::cin.ignore(256, '\n');
        std::cout << "\nInvalid bet. Please try again: ";
        std::cin >> bet;
    }
} 
struct Card //Setting up the structure for the information needed for the cards
{
    std::string suit;
    std::string rank;
    int value;
};
struct Hand //Setting up a structure for tracking the player and dealer hand
{
    Card cards[10];
    int cardCount;
    int bet;
    bool isSplit;
};
class Game //Creating a game function for the blackjack game
{
private:
    //setting up variables and applying structures
    Card deck[52];
    int deckIndex;
    Hand playerHand;
    Hand splitHand;
    Hand dealerHand;
    int playerCredits;
    int handNumber;
    
    void initializeDeck() //Setting up the information for the card structure.
    {
        std::string suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
        std::string ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King", "Ace"};
        int values[] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10, 11};

        deckIndex = 0;
        //Applying the card structure to the deck array index
        for (int i = 0; i < 4; ++i) //For loop for the card suits
        {
            for (int j = 0; j < 13; ++j) //Nested for loop for the card ranks and values
            {
                deck[deckIndex++] = { suits[i], ranks[j], values[j]};
            }
        }
        deckIndex = 0;
        shuffleDeck();
    }
    void shuffleDeck()
    {//Fisher-Yates shuffling algorithm
        for (int i = 0; i < 52; ++i) //For loop to cycle through all 52 cards in the deck
        {
            int r = i + (rand() % (52 - i)); //using var r for random. This outputs a random number between 0 and 51 (the array index)
            Card temp = deck[i]; //creating a temp to store the array index
            deck[i] = deck[r]; //assigning the above index to random index
            deck[r] = temp; //assigning random index to temp to finish the swap of i and r
        }
        deckIndex = 0;
    }
    Card dealCard() 
    {
        return deck[deckIndex++];
    }
    int calculateHandValue(const Hand &hand) //applying the Hand structure to the hand variable for passing playerHand/dealerHand into the function
    {
        int total = 0;
        int aces = 0;
        for (int i = 0; i < hand.cardCount; ++i)//cycling through the hand index checking and adding the value of each card
        {
            total += hand.cards[i].value;
            if (hand.cards[i].rank == "Ace")//checking for any aces in the player hand
                ++aces;
        }
        while (total > 21 && aces > 0)//subtracting 10 from the handTotal in the case that the player has an ace and a total hand value greater than 21
        {
            total -= 10;
            --aces;
        }
        return total;
    }
    void displayHand(const std::string &name, const Hand& hand, bool hideSecondCard = false)//this is to display both the dealers hand and the players hand
    {
        std::cout << name << "'s hand: ";
        int totalValue = calculateHandValue(hand);      
        for (int i = 0; i < hand.cardCount; ++i)
        {
            if (hideSecondCard && i == 1) // this is to hide the dealers second card from the player
            {
                std::cout << "[Hidden] ";
            } 
            else
            {
                std::cout << hand.cards[i].rank << " of " << hand.cards[i].suit << ", ";
            }
        }
        if (!hideSecondCard)
        {
            std::cout << "(Total: " << totalValue << ")";
        }
        std::cout << std::endl;
    }
    void playerTurn(Hand& hand)
    {
        while (true)
        {
            displayHand("Player", hand);
            if (calculateHandValue(hand) == 21)
            {
                std::cout << "BLACKJACK!\n"; break;           
            }
            std::cout << "Hit[H], Stand[S], Pass[P]";
            if (hand.cardCount == 2 && playerCredits >= hand.bet * 2 && !hand.isSplit)
            {
                std::cout << ", Double Down[D]";
            }
            //doubling down after splitting hand
            if (hand.cardCount == 1 && playerCredits >= hand.bet * 3 && hand.isSplit)
            {
                std::cout << ", Double Down[D]";
            }
            if (hand.cardCount == 2 && hand.cards[0].rank == hand.cards[1].rank && !hand.isSplit && playerCredits >= hand.bet * 2)
            {
                std::cout << ", Split[X]";
            }
            std::cout << ": ";

            char choice;
            std::cin >> choice;
            choice = toupper(choice); //This makes the above choice entry uppercase to ensure the game doesn't break.

            if (choice == 'H')
            {
                Card newCard = dealCard();
                hand.cards[hand.cardCount++] = newCard;
                std::cout << "You were dealt: " << newCard.rank << " of " << newCard.suit << '\n';
                int newHandValue = calculateHandValue(hand);
                std::cout << "Player hand total: " << newHandValue << '\n';
                if (newHandValue == 21) { std::cout << "BLACKJACK!\n"; break;}
                if (newHandValue > 21) { std::cout << "BUST!\n"; break;}
            }
             if (choice == 'S') { break;}
            
             if (choice == 'D' && hand.cardCount == 2 && playerCredits >= hand.bet * 2 && !hand.isSplit)
            {//Doubles down on the players bet
                hand.bet *= 2;
                Card newCard = dealCard();
                hand.cards[hand.cardCount++] = newCard;
                std::cout << "You doubled down and were dealt: " << newCard.rank << " of " << newCard.suit << "\n";
                int newHandValue = calculateHandValue(hand);
                std::cout << "Player hand total: " << newHandValue << '\n';
                if (newHandValue == 21) { std::cout << "BLACKJACK!\n"; break; }
                if (newHandValue > 21) { std::cout << "BUST!\n"; break; }
                break;
            }
            //Doubling down after splitting hand
             if (choice == 'D' && hand.cardCount == 1 && playerCredits >= hand.bet * 3 && hand.isSplit)
             {
                hand.bet *= 2;
                Card newCard = dealCard();
                hand.cards[hand.cardCount++] = newCard;
                std::cout << "You doubled down and were dealt: " << newCard.rank << " of " << newCard.suit << "\n";
                int newHandValue = calculateHandValue(hand);
                std::cout << "Player hand total: " << newHandValue << '\n';
                if (newHandValue == 21) { std::cout << "BLACKJACK!\n"; break; }
                if (newHandValue > 21) { std::cout << "BUST!\n"; break; }
                break;
             }
             if (choice == 'P')
             {
                playerCredits -= hand.bet / 2;
                std::cout << "You passed. Dealer takes half your bet.\n";
                hand.bet = 0;
                break;
             }
             if (choice == 'X' && hand.cardCount == 2 && hand.cards[0].rank == hand.cards[1].rank && !hand.isSplit && playerCredits >= hand.bet * 2)
             {
                 std::cout << "\nHand split! You are now playing two hands.\n";

                 splitHand.cards[0] = hand.cards[1]; // Take the second card from the original hand to form the split hand
                 splitHand.cardCount = 1; // Set the split hand card count to 1
                 int splitHandValue = calculateHandValue(splitHand);
                 std::cout << "\nPlayer split hand 1 total: " << splitHandValue << '\n';

                 hand.cardCount = 1; // Remove the second card from the original hand
                 int newHandValue = calculateHandValue(hand);
                 std::cout << "\nPlayer split hand 2 total: " << newHandValue << '\n';
                 hand.isSplit = true;

                 splitHand.bet = hand.bet;

                 break;
             }
             else if (choice != 'H' && choice != 'S' && choice != 'P' && choice != 'D' && choice != 'X')
             {
                 std::cout << "Invalid input" << std::endl;
             }
        }
    }
    void dealerTurn()
    {
        while (calculateHandValue(dealerHand) < 17)
        {
            dealerHand.cards[dealerHand.cardCount++] = dealCard();
        }
        displayHand("Dealer", dealerHand);
    }
    void finishRound(Hand& hand, bool isSplitHand = false)
    {
        int playerTotal = calculateHandValue(hand);
        int dealerTotal = calculateHandValue(dealerHand);        
        int splitTotal = calculateHandValue(splitHand);
        if (!isSplitHand)
        {
            if (playerTotal > 21)
            {
                std::cout << "You lost this hand.\n";
                std::cout << "You lost " << hand.bet << " credits.\n";
                playerCredits -= hand.bet;
            }
            else if (dealerTotal > 21 || playerTotal > dealerTotal)
            {
                std::cout << "You won this hand!\n";
                std::cout << "You won " << hand.bet << " credits!\n";
                playerCredits += hand.bet;
            }
            else if (playerTotal == dealerTotal)
            {
                std::cout << "Tie. Bet returned.\n";
            }
            else
            {
                std::cout << "You lost this hand.\n";
                std::cout << "You lost " << hand.bet << " credits.\n";
                playerCredits -= hand.bet;
            }
        }
        if (isSplitHand)
        {                 
            if (splitTotal > 21)
            {
                std::cout << "You lost your split hand.\n";
                std::cout << "You lost " << splitHand.bet << " credits.\n";
                playerCredits -= splitHand.bet;
            }
            else if (dealerTotal > 21 || splitTotal > dealerTotal)
            {
                std::cout << "You won your split hand!\n";
                std::cout << "You won " << splitHand.bet << " credits!\n";
                playerCredits += splitHand.bet;
            }
            else if (splitTotal == dealerTotal)
            {
                std::cout << "Tie. Split bet returned.\n";
            } 
            else
            {
                std::cout << "You lost this hand.\n";
                std::cout << "You lost " << hand.bet << " credits.\n";
                playerCredits -= splitHand.bet;
            }
        }       
    }
    void resetGame()
    {
        playerCredits = 1000;
        handNumber = 1;
        playerHand.cardCount = 0;
        splitHand.cardCount = 0;
        dealerHand.cardCount = 0;
        playerHand.isSplit = false;
        initializeDeck();
    }

public:
    Game() : playerCredits(1000), deckIndex(0), handNumber(1)
    {
        initializeDeck();
    }
    void play()
    {
        char playAgain = 'Y';

        while (toupper(playAgain) == 'Y')
        {
            resetGame();

            while (playerCredits > 0)
            {
                std::cout << "\nPlaying hand " << handNumber << std::endl;
                std::cout << "\nYou have " << playerCredits << " credits. Enter a minimum bet of 50 credits: ";
                int bet;
                std::cin >> bet;
                inputValidation(bet);

                if (bet > playerCredits)
                {
                    std::cout << "Invalid bet. Please try again.\n";
                    continue;
                }
                if (bet < 50 && playerCredits >= 50)
                {
                    std::cout << "Invalid bet. Please try again.\n";
                    continue;
                }
                if (playerCredits < 50 && bet < playerCredits)
                {
                    std::cout << "Invalid bet. Due to lack of chips you must go all in.\n";
                    continue;
                }

                playerHand.cardCount = 0;
                splitHand.cardCount = 0;
                dealerHand.cardCount = 0;
                playerHand.isSplit = false;

                playerHand.bet = bet;
                playerHand.cards[playerHand.cardCount++] = dealCard(); //These 4 lines of code are the initial dealing of the player cards and dealers card
                dealerHand.cards[dealerHand.cardCount++] = dealCard();
                playerHand.cards[playerHand.cardCount++] = dealCard();
                dealerHand.cards[dealerHand.cardCount++] = dealCard();

                displayHand("Dealer", dealerHand, true);
                playerTurn(playerHand);

                if (playerHand.isSplit)
                {
                    std::cout << "\nPlaying original hand:\n";
                    playerTurn(playerHand);

                    std::cout << "\nPlaying split hand:\n";
                    playerTurn(splitHand);

                    dealerTurn();

                    std::cout << "\nFirst hand total: " << calculateHandValue(playerHand) << std::endl;
                    std::cout << "Dealer hand total: " << calculateHandValue(dealerHand) << std::endl;
                    finishRound(playerHand);

                    std::cout << "\nSplit hand total: " << calculateHandValue(splitHand) << std::endl;
                    std::cout << "Dealer hand total: " << calculateHandValue(dealerHand) << std::endl;
                    finishRound(splitHand, true);
                }
                else if (!playerHand.isSplit)
                {
                    dealerTurn();
                    finishRound(playerHand);
                }
                std::cout << "\nEnd of round.\n";
                shuffleDeck();
                handNumber++;
            }

            std::cout << "\nGame Over. 0 Credits remaining" << std::endl;
            // Ask if the player wants to play again
            std::cout << "Play again? (Y/N): ";
            std::cin >> playAgain;
            while (std::cin.fail() || (toupper(playAgain) != 'Y' && toupper(playAgain) != 'N'))
            {
                std::cin.clear();
                std::cin.ignore(256, '\n');
                std::cout << "Invalid input. Please enter Y or N: ";
                std::cin >> playAgain;
            }
        }
    }
};
int main()
{
    srand(time(0)); //To ensure that every time the deck is shuffled it is a different random order, without this every shuffle would result in the same card order
    Game BlackJack;
    BlackJack.play();
    return 0;
}