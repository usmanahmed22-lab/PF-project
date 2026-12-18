#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdlib.h>
#include <windows.h>
#include <conio.h>

typedef struct {
	char question[100];
	char option[4][50];
	int correctAnswer;
} Puzzle;

typedef struct {
	char encryptedWord[20];
	char correctWord[20];
} LibraryPuzzle;

typedef struct {
	char statements[3][100];
	int correctBox;
} BasementPuzzle;

typedef struct {
	int escaped;
	int cricketBallRecovered;
} GameHistory;

int main(){
	int roomChoice, rewardChoice, boxChoice;
	int answer;
	int attempts;
	int playAgain;
	int puzzleIndex, libraryIndex, memoryIndex, basementIndex;
	char playerAnswer[20];
	int solved = 0;
	int keys = 0;
	int gameCount = 0;
	int ballRecovered = 0;
	GameHistory history[3];
	
	Puzzle *selectedBank;
	srand(time(NULL));
	
	restartGame:
		
		solved = 0;
		keys = 0;
		ballRecovered = 0;
	

	
	
	// Level 1 Kitchen Bank (Odd One Out)
	Puzzle kitchen[6] = {
		{"Chai Ingredients",
			{"Tea leaves", "Milk", "Sugar", "Cooking Oil"},
			4
		},
		
		{"Baking Ingredients",
		{"Flour", "Dish soap", "Yeast", "Baking powder"},
			2	
		},
		{	"Kitchen Spices",
			{"Salt", "Black pepper", "Cumin", "Shampoo"},
			4
		},
		{"Cooking Utensils",
			{"Spatula", "Ladle", "Pillow", "Whisk"},
			3
		},
		{"Dairy Products",
			{"Milk", "Yogurt", "Orange juice", "Cheese"},
			3
		},
		{"Omelette Ingredients",
			{"Eggs", "Onion", "Salt", "Toothpaste"},
			4
		}
	};
	
	// Level 1  Living Room Bank (Odd One Out)
	Puzzle living[6] = {
		{"Living Room Furniture",
			{"Sofa", "Armchair", "Coffee table", "Refrigerator"},
			4
		},
		{"Living Room Decor",
			{"Rug", "Cushion", "Frying pan", "Lamp"},
			3
		},
		{"Entertainment Equipment",
			{"Remote control", "Speaker", "Television", "Garden hose"},
			4
		},
		{"Living Room Accessories",
			{"Curtains", "Wall clock", "Photo frame", "Saucepan"},
			4
		},
		{"Living Room Furniture",
			{"Chopping board", "Armchair", "Ottoman", "Side table"},
			1
		},
		{"Indoor Entertainment",
			{"Board game", "UNO card", "Gardening trowel", "Chessboard"},
			3
		}
	};
	
	//Level 2 Library Bank (Code/Decode)
	LibraryPuzzle library[6] = {
		{"CPPL", "BOOK"},
		{"QBHF", "PAGE"},
		{"TIFMG", "SHELF"},
		{"SFBE", "READ"},
		{"TUPSZ", "STORY"},
		{"MBNQ", "LAMP"}
	};
	
	//Level 3 Bedroom Bank (Memory Challenge)
	char memoryPatterns[6][20] = {
		"A7B2C9",
		"K4M8P1",
		"R2T6X9",
		"B5D1F7",
		"H3J8L2",
		"N6Q1S4"
	};

	//Level 4 Basement Bank (Truth and Lies)
	BasementPuzzle basement[6] = {
	{
		{
			"The key and ball are in Box 1.",
			"The key and ball are in Box 2 or Box 3.",
			"The key and ball are in Box 1 or Box 2."
		},
		3
	},
	{
		{
			"The key and ball are NOT in Box 2.",
			"The key and ball are in Box 2.",
			"The key and the ball are in Box 1 or Box 3."
		},
		2
	},
	{
		{
			"The key and ball are in Box 3.",
			"The key and ball are NOT in Box 3.",
			"The key and ball are NOT in Box 2."
		},
		2
	},
	{
		{
			"The key and ball are NOT in Box 2.",
			"The key and ball are in Box 1.",
			"The key and ball are NOT in Box 1."
		},
		2
	},
	{
		{
			"The key and ball are in Box 1 or Box 3.",
			"The key and ball are in Box 3.",
			"The key and ball are in Box 1 or Box 2."
		},
		2
	},
	{
		{
			"The key and ball are in Box 1 and Box 2.",
			"The key and ball are in Box 2 or Box 3.",
			"The key and ball are in Box 3."
		},
		2
	}		
	};

	//LEVEL 1 - Kitchen / Living Room
	printf("\n================================\n");
    printf("          LEVEL 1\n");
    printf("          ODD ONE OUT\n");
    printf("================================\n");

	do {
		printf("\nChoose one room: \n");
		printf("1. Kitchen\n");
		printf("2. Living Room\n");
		printf("\nEnter your choice: ");
		scanf("%d", &roomChoice);
		
		if(roomChoice < 1 || roomChoice > 2){
			printf("\nInvalid room choice! Select 1 or 2.\n");
		}
	} while(roomChoice < 1 || roomChoice > 2);
	
	if(roomChoice == 1){
		selectedBank = kitchen;
		printf("\nYou entered the Kitchen!\n");
	} else {
		selectedBank = living;
		printf("\nYou entered the Living Room!\n");
	}
	
	
	puzzleIndex = rand()%6;
	attempts = 2;
	
	while (attempts > 0){
		
		printf("\n========================\n");
		printf("    ODD ONE OUT\n");
		printf("========================\n");
		
		printf("\n%s\n", selectedBank[puzzleIndex].question);
		
		for (int i = 0;i < 4; i++){
			printf("%d. %s\n",
				i + 1,
				selectedBank[puzzleIndex].option[i]
			);
		}
	
		printf("\nAttempts remaining: %d\n", attempts);
		printf("Enter your answer: ");
		scanf("%d", &answer);
		
		if(answer < 1 || answer > 4){
			printf("\nInvalid option! Choose between 1 and 4.\n");
			continue;
		}
	
		if(answer == selectedBank[puzzleIndex].correctAnswer){
			printf("\nYou got it right! A key has been revealed.\n");
			solved = 1;
			break;
		}else{
			
		attempts--;
		
		printf("\nThat wasn't correct. The clock is still ticking!");
			if(attempts > 0){
				printf("You have one attempt remaining.\n");
			}
		}
	}


	if(solved == 1){
		keys++;
		printf("\n========================\n");
		printf("    LEVEL 1 COMPLETED\n");
		printf("========================\n");
		
		printf("You collected your first key!\n");
		printf("Keys collected: %d\n", keys);
		printf("The library is now unlocked!\n");
	}else {
		printf("\n========================\n");
		printf("\n    LEVEL FAILED\n");
		printf("========================\n");
		
		printf("You have exhausted both attempts.\n");
	}
	
	printf("\nPress any key to continue...");
	getch();
	system("cls");
	
	if(solved == 0){
		goto gameEnd;
	}
	
	//LEVEL 2 - Library
	solved = 0;
	attempts = 2;
	
	libraryIndex = rand() % 6;
	
	printf("\n================================\n");
    printf("	LEVEL 2\n");
    printf("	THE LIBRARY\n");
    printf("================================\n");

	printf("\nYou entered the Library!\n");
	printf("A mysterious message is written on the wall.\n");
	printf("Decode the word to unlock the next room.\n");
	
	while(attempts > 0){
		printf("\n================================\n");
    	printf("          CAESAR CIPHER\n");
    	printf("================================\n");
	
		printf("\nEncrypted word: %s\n",
		library[libraryIndex].encryptedWord);
		
		printf("\nHint: Shift every letter one position backward.\n");
		printf("Attempts remaining: %d\n", attempts);
		
		printf("\nEnter the decoded word: ");
		scanf("%19s", playerAnswer);
		
		for(int i = 0; playerAnswer[i] != '\0'; i++){
			playerAnswer[i] =toupper((unsigned char)playerAnswer[i]);
		}
		
		if(strcmp(playerAnswer, library[libraryIndex].correctWord) == 0){
			printf("\nThe message has been decoded!\n");
			printf("You hear a lock clicking somewhere nearby...\n");
			
			solved = 1;
			break;
		}else{
			attempts--;
			
			printf("\nIncorrect answer!\n");
			
			if(attempts > 0){
				printf("You have one attempt remaining.\n");
			}
		}
	}
	
	if(solved == 1){
		keys++;
		
		printf("\n================================\n");
    	printf("          LEVEL 2 COMPLETED!\n");
    	printf("================================\n");

		printf("\nYou collected your second key!\n");
		printf("Keys collected: %d\n", keys);
		
		printf("\nThe Bedroom is now unlocked!\n");	
	} else{
		printf("\n================================\n");
    	printf("          LEVEL FAILED\n");
    	printf("================================\n");

		printf("\nYou have exhausted both attempts.\n");
	}

	printf("\nPress any key to continue...");
	getch();
	system("cls");
	
	if(solved == 0){
		goto gameEnd;
	}
	
	//Level 3 - Bedroom
	solved = 0;
	attempts = 2;
	
	memoryIndex = rand() % 6;	
	
	printf("\n================================\n");
    printf("		LEVEL 3\n");
    printf("	THE BEDROOM\n");
    printf("================================\n");
	
	printf("\nYou entered the Bedroom!\n");
	printf("A mysterious pattern will appear on the screen.\n");
	printf("Memorize it carefully. You have 10 seconds!\n");
	
	while(attempts > 0 && solved == 0){
		printf("\n================================\n");
	    printf("          MEMORY CHALLENGE\n");
	    printf("================================\n");

		printf("\nMemorize the pattern\n");
		printf("\n		%s\n", memoryPatterns[memoryIndex]);
		
		Sleep(10000);
		
		system("cls");
		
		printf("\nThe pattern has disappeared!\n");
		printf("Enter the pattern from memory: ");
		scanf("%19s", playerAnswer);
		
		for(int i = 0; playerAnswer[i] != '\0'; i++){
				playerAnswer[i] = toupper((unsigned char)playerAnswer[i]);
		}

		if(strcmp(playerAnswer, memoryPatterns[memoryIndex]) == 0){
			
			printf("\nCorrect! You remembered the pattern!\n");
			solved = 1;
		} else{
			attempts--;
			
			printf("\nIncorrect pattern!\n");
			
			if(attempts > 0){
				printf("You have one attempt remaining.\n");
				printf("The same pattern will appear again.\n");
			}
		}
	}
	
	if(solved == 1){
		keys++;
		
		printf("\n================================\n");
	    printf("          LEVEL 3 COMPLETED!\n");
	    printf("================================\n");
	
		printf("\nYou collected your third key!\n");
		printf("Keys collected: %d\n", keys);
		
		printf("\nThe Basement is now unlocked!\n");
	} else{
		
		printf("\n================================\n");
	    printf("          LEVEL FAILED\n");
	    printf("================================\n");

		printf("\nYou have exhausted both attempts.\n");
	}

	printf("\nPress any key to continue...");
	getch();
	system("cls");
	
	if(solved == 0){
		goto gameEnd;
	}
	
	//Level 4 - Basement
	solved = 0;
	attempts = 2;
		
	basementIndex = rand() % 6;
		
	printf("\n================================\n");
    printf("		LEVEL 4\n");
    printf("	THE BASEMENT\n");
    printf("================================\n");
		
	printf("\nYou entered the Basement!\n");
	printf("Three boxes are placed in front of you.\n");
	printf("One contains the Escape Key and the Cricket Ball.\n");
	printf("\nEach box has a statement written on it.\n");
	printf("Exactly ONE statement is true.\n");
	printf("The other TWO statements are false.\n");
	printf("\nIdentify the box containing both items!\n");
	
	while(attempts > 0 && solved == 0){
			
		printf("\n================================\n");
	    printf("          TRUTH AND LIES\n");
	    printf("================================\n");
	
		for(int i = 0; i < 3; i++){
			printf("\nBox %d: %s\n", i + 1, basement[basementIndex].statements[i]);
		}
			
		printf("\nAttempts remaining: %d\n", attempts);
		printf("\nWhich box contains the key and ball?\n");
		scanf("%d", &boxChoice);
			
		if(boxChoice < 1 || boxChoice > 3){
			printf("\nInvalid choice! Select Box 1, 2 or 3.\n");
			continue;
		}
			
			if(boxChoice == basement[basementIndex].correctBox){
				
				printf("\nCorrect! You found the right box!\n");
				solved = 1;
			} else{
				
				attempts--;
				
				printf("\nWrong box! The statements are confusing you.\n");
				
				if(attempts > 0){
					printf("You have one attempt remaining.\n");
				}
			}	
		}
	
	if(solved == 1){
			
		keys++;
			
		printf("\n================================\n");
   		printf("          LEVEL 4 COMPLETED\n");
    	printf("================================\n");

		printf("\nYou collected the Escape Key!\n");
		printf("Keys collected: %d\n", keys);
			
		printf("\nYou can finally escape the mansion!\n");
			
		printf("\nBut wait... the Cricket Ball is still here.\n");
			
		printf("1. Escape Key only\n");
		printf("2. Escape Key and Cricket Ball\n");
		
		do {
			printf("Enter your choice: ");
			scanf("%d", &rewardChoice);
				
			if(rewardChoice < 1 || rewardChoice > 2){
				printf("\nInvalid choice! Select 1 or 2.\n");
			}
		}
		while(rewardChoice < 1 || rewardChoice > 2);
			
		if(rewardChoice == 1){
			printf("\n================================\n");
	    	printf("          MISSION COMPLETED!\n");
	    	printf("================================\n");
				
			ballRecovered = 0;
			printf("\nYou escaped the mansion successfully!\n");
			printf("But you left the Cricket Ball behind.\n");
		} else{
			printf("\n================================\n");
		    printf("          BONUS ACHIEVEMENT!\n");
		    printf("================================\n");
			
			ballRecovered = 1;
			printf("\nYou collected both the Escape Key and Cricket Ball!\n");
			printf("You escaped the mansion with everything you came for!\n");
		}
	} else{
			printf("\n================================\n");
		    printf("          LEVEL FAILED\n");
		    printf("================================\n");
			
			printf("\nYou have exhausted both attempts.\n");
			printf("You couldn't find the Escape Key.\n");
		}

	
	gameEnd:
		
		if(gameCount < 3){
			
			history[gameCount].escaped = solved;
			history[gameCount].cricketBallRecovered = ballRecovered;
			
			gameCount++;
		}
		
		printf("\n================================\n");
    	printf("          GAME OVER\n");
    	printf("================================\n");
    	
    	printf("\n========== GAME HISTORY ==========\n");
    	
    	for(int i = 0; i < gameCount; i++){
    		
    		printf("\nGame %d: ", i + 1);
    		
    		if(history[i].escaped == 0){
    			printf("Failed to escape.");
			} else if(history[i].cricketBallRecovered == 1){
				printf("Escaped with the Key and Cricket Ball!");
			} else{
				printf("Escaped with the Escape Key only.");
			}
		}
		
		if(gameCount == 3) {
			printf("\n\nMaximum of 3 games reached!\n");
			printf("Thank you for playing The Last Key!\n");
			return 0;
		}
    	
    	printf("\n\n===================\n");
    	
    	printf("\nWould you like to play again?\n");
    	printf("1. Play Again\n");
    	printf("2. Exit Game\n");
    	
    	do {
    		printf("\nEnter your choice: ");
    		scanf("%d", &playAgain);
    		
    		if(playAgain < 1 || playAgain > 2){
    			printf("\nInvalid choice! Select 1 or 2.\n");
			}
		} while(playAgain < 1 || playAgain > 2);
		
		if(playAgain == 1){
			goto restartGame;
		}
		
		printf("\nThank you for playing The Last Key!\n");
		
	return 0;
}
