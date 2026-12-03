/*
 - Ice Cream Shop
 - Authors: Ayaan Daraji
            Johnson Malik 
            Mohamed Nasrulah

 - How to run:
    gcc FILENAME.c -o icecream 
    If there are no errors your code compiled successfully type this
    .\icecream.exe
    
   inventory.txt and orders.txt are created automatically

 - EXTENSION: dynamic memory (malloc, realloc, free) for flavors list & orders list
 */
#include <stdio.h>
#include <stdlib.h> // use malloc,realloc
#include <string.h> // use strcpy, strlen, strcmp
#include <limits.h> // INT_MAX 
#include <math.h>   // isfinite

#define NAME_SIZE 40 // MAX 39 char for name
#define BOX_SCOOPS 10 // 1Box has 10 scoops
#define MAX_ITEMS 10000 // maxNumber of flavor/orders 

// Prices in Cents
#define EXTRA_SCOOP_CENTS 100 //  extra scoop =  $1
#define SPRINKLES_CENTS 50 // sprinkles cost $.50
#define CUP_CENTS 25 // cupCosts $.25
#define CONE_CENTS 75 // coneCosts $.75
#define MAX_SCOOPS 3 // 3 scoops max
#define LOW_STOCK 5 // <= 5 scoop = low stock

#define MAX_MONEY_CENTS (INT_MAX - 400) // safe limit for money

#define INPUT_CLOSED -1 // special value that means "input has ended"

#define HEADER_WIDTH 38 // width of titleBoxes

//Struct of IceCream
struct IceCream { // 1 ice cream flavor
	char flavor[NAME_SIZE]; // flavor name
	int priceCents; // price - cents
	int stock; // scoops left
};

//Struct of Orders
struct Order {
	char customer[NAME_SIZE]; // customer Name
	char flavor[NAME_SIZE]; // flavor they took
	int scoops; // No of  scoops
	int sprinkles; // 1/0
	char container[10]; // Cup/Cone
	int totalCents; // OrderPrice
	int paidCents; // money customer give
	int changeCents; // money returned
};

struct IceCream *flavors = NULL; // list of flavors
struct Order *orders = NULL; // list of orders

int flavorCount = 0; // how many flavors in list
int orderCount = 0; // how many orders in list

int cups = 20; // Default cups stock
int cones = 20; // default cones stock

// All fn prototypes with its descriptions

int getText(char text[], int size); // prototype - read line of text
int getInt(void); // prototype - read wholeNumber
int getMoneyCents(void); // prototype - read dollars in cents
void printMoney(int cents); // prototype - print cents
void printBorder(void); // prototype - print border
void printHeader(const char *title); //prototype - print titleBox

void initializeShop(void); //prototype - set up default flavors (3 Default)
void loadInventory(void); //prototype -  read inventory file
void loadOrders(void); // prototype -  Read orders file
int saveInventory(void); //prototype -  write inventory file
int saveOrders(void); //prototype -  write orders file

void displayInventory(void); //prototype - shows stock
void refillInventory(void);//prototype - Add stock
void addFlavor(void); //prototype - add new flavor
void removeFlavor(void); //prototype - delete Flavor
void showMenu(void);//prototype - show flavors & prices
int calculateTotal(int priceCents, int scoops, int sprinkles, int container); //prototype - Calc totals
void placeOrder(void); //prototype - take order
void viewOrders(void); //prototype  - show order history

/*
 * Function: main
 * Purpose: Starts the program, loads the saved information, and keep displaying
 *          the main menu till user choose Exit.
 * Inputs: None.
 * Returns: 0 when the program closes successfully.
 */
 
int main(void) { // Program starts
	int choice; // menu number the user picks

	loadInventory(); // load saved stock from file
	loadOrders(); // load saved orders from file

	do {   // Repeat menu until user exit
		printHeader("ICE CREAM SHOP");
		printf("1. Customer - New Order\n");
		printf("2. Display Inventory\n");
		printf("3. Refill Inventory\n");
		printf("4. Add New Flavor\n");
		printf("5. Remove Flavor\n");
		printf("6. View Previous Orders\n");
		printf("7. Exit\n");
		printf("--------------------------------------\n");
		printf("Enter your choice: "); // User enter his choice

		choice = getInt();

		switch (choice) { // run code based on number (switch case)
		case 1:
			placeOrder(); // Do new order
			break;

		case 2:
			displayInventory(); // show stocks
			break;

		case 3:
			refillInventory(); // Add stock
			break;

		case 4:
			addFlavor(); // add NewFlavor
			break;

		case 5:
			removeFlavor(); // remove flavor
			break;

		case 6:
			viewOrders(); // show order History
			break;

		case 7:
			printf("\nThank you for visiting!\n"); // Exit
			break;

		case INPUT_CLOSED:
			printf("\nInput closed. Exiting program.\n");
			choice = 7; // act like they picked exit
			break;

		default:
			printf("\nInvalid choice. Try again.\n"); // tell owner no is invalid
		}

	} while (choice != 7);

	free(flavors); // free flavor memory before Exiting
	free(orders); // free order memory before Exiting

	flavors = NULL;
	orders = NULL;

	return 0;
}

// Reads one line from the keyboard Returns 1 if read & 0 if input ended
/*
 * Function: getText
 * Purpose: Reads one line of text from the keyboard and removes the newline.
 * Inputs: text is the character array where the typed text is stored. It is
 *         provided by the function that calls getText. size is the maximum
 *         number of characters that can be stored also provided by the caller.
 * Returns: 1 if text was read, or 0 if the input has ended. The text is stored
 *          in the text array, not returned as a separate value.
 */
 
int getText(char text[], int size) {
	int ch; // use remove extra characters

	if (fgets(text, size, stdin) == NULL) {
		text[0] = '\0'; // make text empty
		return 0;
	}

	if (strchr(text, '\n') == NULL) {
		while ((ch = getchar()) != '\n' && ch != EOF) { // read&drop extra char
		}
	}

	text[strcspn(text, "\n")] = '\0';
	return 1;
}


//Asks for a whole number until valid Returns INPUT_CLOSED if input ended
/*
 * Function: getInt
 * Purpose: Asks the user to enter a whole number and checks if it is valid.
 * Inputs: The prompt is the message shown to the user. The minimum & maximum
 *         values set the allowed number range.
 * Returns: The number entered by the user, or INPUT_CLOSED if the input ends.
 */
 
int getInt(void) { // reads wholeNo
	char input[100]; // holds what user typed
	char *end; // points to where the number stopped
	long value;

	while (1) { // keep asking till get goodNumber
		if (!getText(input, sizeof(input))) { // read line & check if input ended
			return INPUT_CLOSED; // tell input ended
		}

		value = strtol(input, &end, 10); // turn text into int

		while (*end == ' ' || *end == '\t') { // skip spaces after no
			end++; // move to the next char
		}

		if (end != input && *end == '\0' && value >= 0 && value <= INT_MAX) { // we read number
			return (int)value; // give back number
		}

		printf("Enter a valid number! "); // tell the user to try again
	}
}

//Keeps asking for a dollar amount & turns it into cents & gives back INPUT_CLOSED if input ends
/*
 * Function: getMoneyCents
 * Purpose: Gets a money amount from the user & converts it into cents.
 * Inputs: The prompt is the message shown when asking the user for an amount.
 * Returns: The amount in cents, or INPUT_CLOSED if the input ends.
 */

int getMoneyCents(void) { // reads dollars & returns cents
	char input[100]; // holds what user typed
	char *end;
	double amount; // dollar amount we read

	while (1) { // keep asking until the amount is in range
		if (!getText(input, sizeof(input))) { // read line & check if input ended
			return INPUT_CLOSED; // tell input ended
		}

		amount = strtod(input, &end); // turn text into decimal numbers

		while (*end == ' ' || *end == '\t') { // skip spaces after number (formating)
			end++; // move to next character
		}

		if (end != input && *end == '\0' && isfinite(amount) &&
		        amount >= 0.0 && amount <= MAX_MONEY_CENTS / 100.0) { //check if negative or too big
			return (int)(amount * 100.0 + 0.5); // dollars to cents (rounded)
		}

		printf("Enter a valid amount: $"); // tell the user try again
	}
}

// Prints an amount in cents as dollars example : 399 shows $3.99
/*
 * Function: printMoney
 * Purpose: Displays an amount in cents using dollars & cents.
 * Inputs: The amount to display stored as an integer number of cents.
 * Returns: Nothing - It prints the formatted amount on the screen.
 */
 
void printMoney(int cents) {
	printf("$%d.%02d", cents / 100, cents % 100); // dollars &  cents with 2 digit MAX
}


//Draws the top / bottom line of a title box
/*
 * Function: printBorder
 * Purpose: Prints the top or bottom line of a title box.
 * Inputs: None. It uses HEADER_WIDTH to decide how long the line should be.
 * Returns: Nothing - It prints the border on the screen.
 */
 
void printBorder(void) { // prints the top/bottom line of box
	printf("+");

	for (int i = 0; i < HEADER_WIDTH - 2; i++) { // repeat for the space between the corners
		printf("-"); // print dash
	}

	printf("+\n"); // right corner & new line
}

//Prints a title in the middle of a box (formating)
/*
 * Function: printHeader
 * Purpose: Displays a title in the center of a box.
 * Inputs: The title text that should appear inside the box.
 * Returns: Nothing. It prints the title on the screen.
 */
 
void printHeader(const char *title) { // prints title in  box
	int inside = HEADER_WIDTH - 2;
	int len = (int)strlen(title); // length of title
	int left = (inside - len) / 2; // spaces on left side
	int right = inside - len - left; // spaces on right side

	printf("\n"); // empty line above box
	printBorder();      // topLine
	printf("|%*s%s%*s|\n", left, "", title, right, "");
	printBorder();
}

// Sets up the starting shop 3 flavors, 20 cups, 20 cones (default)
/*
 * Function: initializeShop
 * Purpose: Sets up the default shop inventory when there is no valid saved
 *          inventory to use.
 * Inputs: None.
 * Returns: Nothing. It creates the starting flavors , price and sets the initial
 *          number of scoops, cups, and cones.
 */
 
void initializeShop(void) {
	struct IceCream *temp; // temporary pointer for new memory

	temp = malloc(3 * sizeof(struct IceCream)); // allocate memory for 3 flavors

	if (temp == NULL) { // NULL means Computer had no memory
		printf("Memory allocation failed.\n"); 
		exit(1);
	}

	flavors = temp; // use new memory as flavor list

	// Prices are in centes
	strcpy(flavors[0].flavor, "Vanilla"); // first flavor name
	flavors[0].priceCents = 250; // Price = $2.50
	flavors[0].stock = 10; // 10 scoops

	strcpy(flavors[1].flavor, "Chocolate"); // second flavor name
	flavors[1].priceCents = 399; // Price = $3.99
	flavors[1].stock = 10; // 10 scoops

	strcpy(flavors[2].flavor, "Strawberry"); // third flavor name
	flavors[2].priceCents = 325; // Price = $3.25
	flavors[2].stock = 10; // 10 scoops

	flavorCount = 3; // we have 3 flavors only (default)
	cups = 20; // start with 20 cups (default)
	cones = 20; // start with 20 cones (default)
}

// End of initializing the shop (Default work complted)

// inventory file format -
//   line 1:-     cups    | cones   |   flavorCount
//   each line:-  flavorName    |   priceCents  |stockInScoops
//
// orders file format -
//   customer   |flavor |scoops |sprinkles  |container  |totalCents |paidCents  |changeCents

//  Saves the cups, cones, flavors to inventory file
//  Gives back 1 if it saved & 0 if it didn't

/*
 * Function: saveInventory
 * Purpose: Saves the current flavors and available stock in inventory.txt.
 * Inputs: The current flavor list, the number of flavors, and the available
 *         number of cups and cones.
 * Returns: 1 if the inventory was saved successfully or 0 if saving failed.
 */
 
int saveInventory(void) { // writes inventory to file
	FILE *file = fopen("inventory.txt", "w"); // open the file for writing

	if (file == NULL) { // NULL = it could not open
		printf("Could not save inventory.txt.\n"); 
		return 0;
	}

	fprintf(file, "%d|%d|%d\n", cups, cones, flavorCount); // first line => cups | cones | flavor count

	for (int i = 0; i < flavorCount; i++) { // go through every flavor
		fprintf(file, "%s|%d|%d\n", // write name, price, stock in one line
		        flavors[i].flavor, //  flavor name
		        flavors[i].priceCents, // price (cents)
		        flavors[i].stock); //  scoops left
	}

	if (fclose(file) != 0) { // close the file
		printf("Could not finish saving inventory.txt.\n"); 
		return 0;
	}

	return 1;
}

// Saves every order to orders file
// Gives back 1 if it saved & 0 if it didn't
/*
 * Function: saveOrders
 * Purpose: Saves the customer orders and their payment details in orders.txt.
 * Inputs: The list of orders and the number of orders to save.
 * Returns: 1 if the orders were saved successfully or 0 if saving failed.
 */
 
int saveOrders(void) { // writes all orders in file
	FILE *file = fopen("orders.txt", "w"); // open the file to writing

	if (file == NULL) { // NULL = could not open
		printf("Could not save orders.txt.\n"); 
		return 0;
	}

	for (int i = 0; i < orderCount; i++) { // go through every order (History)
		fprintf(file, "%s|%s|%d|%d|%s|%d|%d|%d\n", // write all fields in one line
		        orders[i].customer, // customer name
		        orders[i].flavor, // flavor
		        orders[i].scoops, // no of scoops
		        orders[i].sprinkles, // sprinkles yes/no
		        orders[i].container, // Cup/Cone
		        orders[i].totalCents, // total price
		        orders[i].paidCents, // money paid
		        orders[i].changeCents); // change given
	}

	if (fclose(file) != 0) {
		printf("Could not finish saving orders.txt.\n"); 
		return 0;
	}

	return 1;
}


// Reads inventory.txt when the program starts.
// If the file is missing or not working it uses the default shop instead
/*
 * Function: loadInventory
 * Purpose: reads and loads the saved inventory from inventory.txt when the program starts.
 * Inputs: The inventory information is read from the file.
 * Returns: 1 if the inventory was loaded or created successfully or 0 if
 *          something went wrong.
 */

void loadInventory(void) { // reads inventoryFile
	FILE *file = fopen("inventory.txt", "r"); // open file for reading
	char line[200]; // holds one line
	int savedCups; // cups from file
	int savedCones; // cones from file
	int savedCount; // no of flavors from file
	int loaded = 1;
	struct IceCream *temp = NULL;

	if (file == NULL) { // no file (for first run or different device)
		initializeShop(); // use default flavors
		saveInventory(); // create the file
		return;
	}

	if (fgets(line, sizeof(line), file) == NULL || // read 1st line & fail if empty
	        sscanf(line, "%d|%d|%d", // pull numbers from line
	               &savedCups, &savedCones, &savedCount) != 3 || // fail if we did not get all 3
	        savedCups < 0 || savedCones < 0 || // fail if cups or cones are negative or not pulled
	        savedCount < 0 || savedCount > MAX_ITEMS) { // fail if count is negative/too big
		loaded = 0;
	}

	if (loaded && savedCount > 0) { // only make memory if file is good & contains flavors
		temp = malloc((size_t)savedCount * sizeof(struct IceCream)); // ask space for all flavors

		if (temp == NULL) {
			loaded = 0;
		}
	}

	for (int i = 0; loaded && i < savedCount; i++) { // read each flavor line
		char name[NAME_SIZE]; // flavor name from file
		int priceCents; // price from file
		int stock; // stock from file

		if (fgets(line, sizeof(line), file) == NULL || // read next line & fail if missing
		        sscanf(line, "%39[^|]|%d|%d", // split line into name, price, stock by |
		               name, &priceCents, &stock) != 3 || // fail if not get all 3
		        strlen(name) == 0 || // fail if the name empty
		        priceCents < 0 || priceCents > MAX_MONEY_CENTS ||
		        stock < 0) { // fail if the stock is -
			loaded = 0;
		} else {
			strcpy(temp[i].flavor, name); // save name
			temp[i].priceCents = priceCents; // save price
			temp[i].stock = stock; // save stock
		}
	}

	fclose(file);



	if (!loaded) { // the file didnt work
		free(temp);
		printf("Inventory file was invalid.\n"); 
		initializeShop(); // use default flavors
		saveInventory(); // overwrite file
		return;
	}

	flavors = temp; // loaded list becomes real list
	flavorCount = savedCount; // save flavors
	cups = savedCups; // save cups
	cones = savedCones; // save cones

	printf("Inventory loaded Successfully\n"); 
}


// Reads old orders from orders.txt
/*
 * Function: loadOrders
 * Purpose: Reads & Loads the previous customer orders from orders.txt.
 * Inputs: The saved order information is read from the file.
 * Returns: Nothing - It stores the valid orders in memory.
 */

void loadOrders(void) { // reads orders file
	FILE *file = fopen("orders.txt", "r"); // open file for reading
	char line[250]; // holds one line from file

	if (file == NULL) { // in first run it create empty orders file
		saveOrders();
		return;
	}

	while (fgets(line, sizeof(line), file) != NULL) { // read line by line till end
		struct Order newOrder; // a place to hold order
		struct Order *temp; // temporary pointer

		if (sscanf(line,
		           "%39[^|]|%39[^|]|%d|%d|%9[^|]|%d|%d|%d", // the format
		           newOrder.customer, // customer name
		           newOrder.flavor, // flavor
		           &newOrder.scoops, // scoops
		           &newOrder.sprinkles, // sprinkles
		           newOrder.container, // Cup/Cone
		           &newOrder.totalCents, // total
		           &newOrder.paidCents, // paid
		           &newOrder.changeCents) != 8) { // change & check we got all 8
			continue;
		}

		if (newOrder.scoops < 1 || // scoops must be at least 1
		        (newOrder.sprinkles != 0 && newOrder.sprinkles != 1) || // sprinkles 0 or 1
		        (strcmp(newOrder.container, "Cup") != 0 && // container must be Cup/Cone
		         strcmp(newOrder.container, "Cone") != 0) || // container must be Cup/Cone
		        newOrder.totalCents < 0 || // total cannot be negative
		        newOrder.paidCents < newOrder.totalCents || // paid should not be less than total
		        newOrder.changeCents < 0 || // change cannot be negative
		        orderCount >= MAX_ITEMS) {
			continue;
		}

		// realloc into temp so we don't lose the old array if it fails
		temp = realloc(orders, (size_t)(orderCount + 1) * sizeof(struct Order)); // make list one bigger

		if (temp == NULL) { // No memory available
			printf("Could not load more previous orders\n"); 
			break;
		}

		orders = temp; // use bigger list
		orders[orderCount] = newOrder; // put new order in the last spot
		orderCount++;
	}

	fclose(file);

	printf("%d previous orders loaded\n", orderCount); // tell user & how many lOaded
}

// Shows each flavor with its price & scoops left + how many cups and cones we have
/*
 * Function: displayInventory
 * Purpose: Shows the current flavors, prices, and available stock of scoops.
 * Inputs: The current inventory & the number of flavors.
 * Returns: Nothing - It displays the inventory on the screen.
 */
void displayInventory(void) { // shows all stock
	printHeader("INVENTORY");

	if (flavorCount == 0) { // no flavors at all
		printf("No flavors available.\n"); // tell owner
	}

	for (int i = 0; i < flavorCount; i++) { // go through each flavor
		printf("%d. %s | ", i + 1, flavors[i].flavor); // number & name (starts at 1)
		printMoney(flavors[i].priceCents); // price
		printf(" | %d scoops", flavors[i].stock); // scoops left

		if (flavors[i].stock == 0) {
			printf(" - FINISHED"); // say its finished
		} else if (flavors[i].stock <= LOW_STOCK) {
			printf(" - LOW STOCK"); // warn user
		}

		printf("\n");
	}

	printf("\nCups: %d\n", cups); // show cups
	printf("Cones: %d\n", cones); // show cones
	printf("--------------------------------------\n");
}

// Lets the owner add more stock for a flavor,cups,cones
/*
 * Function: refillInventory
 * Purpose: Allows the owner to add more ice cream scoops, cups, and cones.
 * Inputs: The current inventory and the available cup and cone amounts.
 * Returns: Nothing - It updates the stock with the amounts entered by the owner.
 */
 
void refillInventory(void) { // adds more stock
	int choice; // menu number
	int amount; // how many to add
	int flavorChoice; // which flavor
	int scoopsToAdd; // scoops to add

	printHeader("REFILL INVENTORY"); // show title box

	printf("1. Refill an ice cream flavor\n");
	printf("2. Refill cups\n");
	printf("3. Refill cones\n");
	printf("4. Back to main menu\n");
	printf("Choose an option: "); // ask owner

	choice = getInt(); // read number

	if (choice == 1) { // refill flavor
		if (flavorCount == 0) { // no flavors to refill
			printf("No flavors available to refill\n"); 
			return;
		}

		showMenu(); // show flavors

		printf("Choose a flavor: "); // ask which flavor
		flavorChoice = getInt(); // read number

		if (flavorChoice < 1 || flavorChoice > flavorCount) { // number is not on list
			printf("Invalid flavor choice\n"); 
			return;
		}

		printf("How many boxes do you want to add? (%d scoops each) ", BOX_SCOOPS); // ask for boxes
		amount = getInt();

		if (amount <= 0 || amount > INT_MAX / BOX_SCOOPS) { // zero/closed input/ too big
			printf("Invalid number of boxes\n"); 
			return;
		}

		scoopsToAdd = amount * BOX_SCOOPS; // boxes times 10 scoops (1Box = 10Scoops)

		if (flavors[flavorChoice - 1].stock > INT_MAX - scoopsToAdd) {
			printf("Inventory amount is too large.\n"); // tell owner
			return;
		}

		flavors[flavorChoice - 1].stock += scoopsToAdd; // add scoops ( -1 because lists start at 0)

		if (saveInventory()) { // save & check
			printf("%s refilled & saved successfully!\n", 
			       flavors[flavorChoice - 1].flavor);
		}

		printf("New stock: %d scoops\n", flavors[flavorChoice - 1].stock); // show new amount

	} else if (choice == 2) { // refill cups
		printf("How many cups do you want to add? ");
		amount = getInt();

		if (amount <= 0 || cups > INT_MAX - amount) { // zero/closed input/too big
			printf("Invalid amount.\n"); 
			return;
		}

		cups += amount; // add cups

		if (saveInventory()) { // save & check it worked
			printf("Cups refilled and saved. New quantity: %d\n", cups);
		}

	} else if (choice == 3) { // refill cones
		printf("How many cones do you want to add? ");
		amount = getInt();

		if (amount <= 0 || cones > INT_MAX - amount) { // zero/closed input/too big
			printf("Invalid amount.\n");
			return;
		}

		cones += amount; // add cones

		if (saveInventory()) { // save & check
			printf("Cones refilled and saved. New quantity: %d\n", cones);
		}

	} else if (choice != 4) {
		printf("Invalid choice.\n"); 
	}
}

// Adds a new flavor as long as the name is valid & we don't already have it
/*
 * Function: addFlavor
 * Purpose: Allows the owner to add a new flavor to the menu.
 * Inputs: The current flavor list and the number of flavors.
 * Returns: Nothing - It adds the new flavor and updates the flavor list.
 */
 
void addFlavor(void) { // adds new flavor
	struct IceCream *temp; // temporary pointer for bigger list
	char newName[NAME_SIZE]; // name of new flavor
	int newPriceCents; // price of new flavor
	int newStock; // starting scoops

	printHeader("ADD NEW FLAVOR"); // show title box

	if (flavorCount >= MAX_ITEMS) { // list is full
		printf("Too many flavors.\n"); // tell owner
		return;
	}

	printf("Enter flavor name: ");

	if (!getText(newName, sizeof(newName))) { // read name
		printf("\nInput closed. Nothing was added.\n"); 
		return;
	}

	if (strlen(newName) == 0 || strchr(newName, '|') != NULL) {
		printf("Invalid flavor name.\n"); 
		return;
	}

	for (int i = 0; i < flavorCount; i++) { // check every flavor
		if (strcmp(flavors[i].flavor, newName) == 0) { // 0 means names match
			printf("This flavor already exists.\n"); 
			return;
		}
	}

	printf("Enter flavor price: $"); // ask for price
	newPriceCents = getMoneyCents(); // read as cents

	if (newPriceCents == INPUT_CLOSED) {
		printf("\nInput closed - Nothing was added.\n");
		return;
	}

	printf("Enter starting stock in scoops: "); // ask for starting scoops
	newStock = getInt();

	if (newStock == INPUT_CLOSED) {
		printf("\nInput closed. Nothing was added.\n"); 
		return;
	}

	temp = realloc(flavors, (size_t)(flavorCount + 1) * sizeof(struct IceCream)); // make list one bigger

	if (temp == NULL) { // No memory available
		printf("Memory allocation failed.\n"); 
		return;
	}

	flavors = temp; // use bigger list

	strcpy(flavors[flavorCount].flavor, newName); // save name in the last place
	flavors[flavorCount].priceCents = newPriceCents; // save price
	flavors[flavorCount].stock = newStock; // save stock

	flavorCount++; //  one more flavor ++

	if (saveInventory()) { // save & check
		printf("%s added & saved successfully!!\n", newName); 
	}
}

// Removes the flavor the owner picks & closes the gap in the list
/*
 * Function: removeFlavor
 * Purpose: Allows the owner to remove an existing flavor from the menu.
 * Inputs: The current flavor list and the number of flavors.
 * Returns: Nothing - It removes the selected flavor and updates the list.
 */
 
void removeFlavor(void) {
	int choice; // which flavor to remove
	struct IceCream *temp; // temporary pointer for smaller list

	printHeader("REMOVE FLAVOR"); // show the titleVox

	if (flavorCount == 0) { // nothing to remove
		printf("No flavors available\n"); 
		return;
	}

	showMenu(); // show flavors

	printf("Choose the flavor to remove: "); // ask which one
	choice = getInt(); // read number

	if (choice < 1 || choice > flavorCount) { // number is not on the list
		printf("Invalid choice\n");
		return;
	}

	printf("%s has been removed.\n", flavors[choice - 1].flavor);

	for (int i = choice - 1; i < flavorCount - 1; i++) { // start at removed spot
		flavors[i] = flavors[i + 1]; // copy next flavor into this spot
	}

	flavorCount--;

	if (flavorCount == 0) { // list is empty now
		free(flavors); // give the memory back
		flavors = NULL; // stop pointing at freed memory
	} else { // there are still flavors
		temp = realloc(flavors, (size_t)flavorCount * sizeof(struct IceCream)); // make the list smaller

		if (temp != NULL) { // it worked
			flavors = temp; // use the smaller list
		}
	}

	if (saveInventory()) { // save & check
		printf("Inventory changes saved successfully\n"); 
	}
}

// Shows the numbered list of flavors with their prices & scoops left
/*
 * Function: showMenu
 * Purpose: Displays the available flavors, their prices, and remaining scoops.
 * Inputs: The flavor list and the number of flavors in the menu.
 * Returns: Nothing - It prints the menu on the screen.
 */

void showMenu(void) {
	printHeader("ICE CREAM MENU"); // show title box

	for (int i = 0; i < flavorCount; i++) { // go through each flavor
		printf("%d. %s - ", i + 1, flavors[i].flavor); // number & name
		printMoney(flavors[i].priceCents); // price
		printf(" (%d scoops left)\n", flavors[i].stock); // scoops left
	}

	printf("--------------------------------------\n"); // separatorLine
	printf("Extra scoop: "); // label
	printMoney(EXTRA_SCOOP_CENTS); // extra scoop price
	printf(" each | Sprinkles: "); // label
	printMoney(SPRINKLES_CENTS); // sprinkles price
	printf("\n");
}



// calcs what order costs in cents
// The flavor's price already covers the first scoop
/*
 * Function: calculateTotal
 * Purpose: Calculates the total price of a customer's order, including
 *          extra scoops, sprinkles and the selected container.
 * Inputs: The selected flavor and the order details, such as scoops,
 *         sprinkles, and container type.
 * Returns: The total order price in cents.
 */

int calculateTotal(int priceCents, int scoops, int sprinkles, int container) { // order price
	int total = priceCents + (scoops - 1) * EXTRA_SCOOP_CENTS; // first scoop +  extra scoops

	if (sprinkles == 1) { // want sprinkles
		total += SPRINKLES_CENTS; // add sprinkles cost
	}

	if (container == 1) { // they choose cup
		total += CUP_CENTS; // add cup price
	} else { // they chose cone
		total += CONE_CENTS; // add cone price
	}

	return total;
}

// Takes a customers order & payment then updates the stock & saves the file
/*
 * Function: placeOrder
 * Purpose: Handles the customer's order, payment and inventory updates.
 * Inputs: The customer information, available flavors, and current stock.
 * Returns: Nothing - It processes the order and saves the updated information.
 */
 
void placeOrder(void) {
	char customerName[NAME_SIZE]; // customer name
	int flavorChoice; // flavor no they picked
	int scoops; // no of scoops
	int sprinklesChoice; // 1/0
	int containerChoice; // 1 = cup & 2 = cone
	int totalCents; // totalPrize of order
	int paidCents; // money customer gives
	int changeCents; // money we give back
	struct IceCream *selectedFlavor; // points to chosen flavor
	struct Order *temp; // temporary pointer for bigger list

	printHeader("NEW CUSTOMER ORDER"); // show title box

	printf("Enter customer name: "); // ask for name

	if (!getText(customerName, sizeof(customerName))) {
		printf("\nInput closed - Order cancelled.\n");
		return;
	}

	if (strlen(customerName) == 0 || strchr(customerName, '|') != NULL) { // empty name
		printf("Please enter a valid name.\n");
		return;
	}

	if (flavorCount == 0) { // no flavors to sell
		printf("No ice cream available\n"); 
		return;
	}

	showMenu();

	printf("Choose a flavor: ");
	flavorChoice = getInt();

	if (flavorChoice < 1 || flavorChoice > flavorCount) { // no is not on the list
		printf("Invalid flavor choice\n");
		return;
	}

	selectedFlavor = &flavors[flavorChoice - 1]; // point to chosen flavor

	if (selectedFlavor->stock == 0) {
		printf("Sorry! We are out of this flavor\n");
		return;
	}

	printf("How many scoops? (1-%d): ", MAX_SCOOPS); // ask for scoops
	scoops = getInt();

	if (scoops < 1 || scoops > MAX_SCOOPS) { // if not between 1 - 3
		printf("Please choose between 1 and %d scoops.\n", MAX_SCOOPS);
		return;
	}

	if (scoops > selectedFlavor->stock) { // they want more than what  we have
		printf("Not enough %s available\n", selectedFlavor->flavor);
		printf("Only %d scoops are remaining\n", selectedFlavor->stock); // show how many left
		return;
	}

	printf("Add sprinkles? (1 = Yes, 0 = No): "); // ask sprinkle
	sprinklesChoice = getInt();

	if (sprinklesChoice != 0 && sprinklesChoice != 1) { // must be 0 / 1
		printf("Invalid choice\n");
		return;
	}

	printf("\nChoose container:\n"); // ask for cup/cone
	printf("1. Cup (");
	printMoney(CUP_CENTS);
	printf(")\n2. Cone (");
	printMoney(CONE_CENTS);
	printf(")\nEnter choice: ");

	containerChoice = getInt();

	if (containerChoice == 1) { // they chose a cup
		if (cups <= 0) { // no cups left
			printf("Sorry! Cups are finished.\n");
			return;
		}
	} else if (containerChoice == 2) { // they chose a cone
		if (cones <= 0) { // no cones left
			printf("Sorry! Cones are finished.\n");
			return;
		}
	} else { // not 1 or 2
		printf("Invalid container choice.\n");
		return;
	}

	totalCents = calculateTotal(selectedFlavor->priceCents, scoops, sprinklesChoice, containerChoice);
	// calc the price using all choices

	printHeader("ORDER SUMMARY");
	printf("Customer: %s\n", customerName); // show name
	printf("Flavor: %s\n", selectedFlavor->flavor); // show flavor
	printf("Scoops: %d\n", scoops); // show the scoops
	printf("Sprinkles: %s\n", sprinklesChoice == 1 ? "Yes" : "No"); // show Yes/ No
	printf("Container: %s\n", containerChoice == 1 ? "Cup" : "Cone"); // show Cup/Cone
	printf("Total: ");
	printMoney(totalCents); // show total
	printf("\n--------------------------------------\n"); // (Formating)

	// Keep asking until they pay enough Entering 0 cancels:-

	while (1) {
		printf("Enter payment amount (0 to cancel): $"); // ask for money
		paidCents = getMoneyCents(); // read it as cents

		if (paidCents == INPUT_CLOSED) { // input ended
			printf("\nInput closed. Order cancelled.\n");
			return;
		}

		if (paidCents == 0) { // the user typed 0
			printf("Order cancelled :(\n");
			return;
		}

		if (paidCents >= totalCents) { // they paid enough
			break;
		}

		printf("Not enough money! You need "); // not enough
		printMoney(totalCents - paidCents); // how much is missing
		printf(" more.\n\n"); // how much not enough
	}

	changeCents = paidCents - totalCents; // change = paid - total

	if (orderCount >= MAX_ITEMS) { // the order list is full
		printf("Too many orders. Cannot save another order.\n");
		return;
	}

	temp = realloc(orders, (size_t)(orderCount + 1) * sizeof(struct Order)); // make the list one bigger

	if (temp == NULL) { // no memory available
		printf("Could not save order in memory.\n");
		return;
	}

	orders = temp; // use bigger list

	strcpy(orders[orderCount].customer, customerName); // save name
	strcpy(orders[orderCount].flavor, selectedFlavor->flavor); // save flavor
	orders[orderCount].scoops = scoops; // save scoops
	orders[orderCount].sprinkles = sprinklesChoice; // save sprinkles choice

	if (containerChoice == 1) { // a cup
		strcpy(orders[orderCount].container, "Cup"); // save Cup
		cups--;
	} else { // a cone
		strcpy(orders[orderCount].container, "Cone"); // save Cone
		cones--;
	}

	orders[orderCount].totalCents = totalCents; // save total
	orders[orderCount].paidCents = paidCents; // save payment
	orders[orderCount].changeCents = changeCents; // save change

	orderCount++; // more order
	selectedFlavor->stock -= scoops; // take scoops out of stock

	printf("\nOrder complete!\n"); 
	printf("Your change: ");
	printMoney(changeCents); // show the change
	printf("\nThank you for your order, %s!\n", customerName);

	if (selectedFlavor->stock == 0) { // none left now
		printf("%s is now finished.\n", selectedFlavor->flavor);
	} else if (selectedFlavor->stock <= LOW_STOCK) { // only a few left
		printf("Warning: Only %d scoops of %s remain.\n", // warn the user
		       selectedFlavor->stock, selectedFlavor->flavor); // scoops left & flavor
	}

	// Check if order & inventory were saved
	int ordersSaved = saveOrders();
	int inventorySaved = saveInventory();

	if (ordersSaved == 0 || inventorySaved == 0){

		printf("\nWarning: There was a problem saving the files.\n");
		printf("Please check your files before closing the program.\n");
	}
}

// Shows all past orders how many there were & how much money the shop made
/*
 * Function: viewOrders
 * Purpose: Displays previous customer orders and the total money earned.
 * Inputs: The saved list of customer orders.
 * Returns: Nothing. It prints the order history and earnings on the screen.
 */
 
void viewOrders(void) { // shows all past orders
	int totalEarnedCents = 0; // total money earned

	printHeader("PREVIOUS ORDERS");

	if (orderCount == 0) {
		printf("No previous orders.\n");
		printf("Total Earnings: $0.00\n");
		return;
	} 

	for (int i = 0; i < orderCount; i++) { // go through each order
		printf("\nOrder %d\n", i + 1); // order number
		printf("Customer: %s\n", orders[i].customer); // customer name
		printf("Flavor: %s\n", orders[i].flavor); // flavor
		printf("Scoops: %d\n", orders[i].scoops); // scoops
		printf("Sprinkles: %s\n", orders[i].sprinkles == 1 ? "Yes" : "No"); // Yes/ No
		printf("Container: %s\n", orders[i].container); // Cup/Cone

		printf("Total: ");
		printMoney(orders[i].totalCents); // total price
		printf("\nPaid: ");
		printMoney(orders[i].paidCents); // money paid
		printf("\nChange: ");
		printMoney(orders[i].changeCents); // change given
		printf("\n--------------------------------------\n");

		if (totalEarnedCents <= INT_MAX - orders[i].totalCents) { // adding will notOverflow
			totalEarnedCents += orders[i].totalCents; // add this order to total
		}
	}

	printHeader("SHOP EARNINGS");
	printf("Total Orders: %d\n", orderCount); // number of orders
	printf("Total Money Earned: ");
	printMoney(totalEarnedCents); // total money
	printf("\n--------------------------------------\n");
}
