#include <stdlib.h>
#include <unistd.h>
// #include <strings.h>
#include <string.h>
#include <locale.h>
#ifndef __HAMMOCK_GUI_H
#include "gui.h"
#endif


#include <wchar.h>
#define _XOPEN_SOURCE_EXTENDED 1
#include "webClient.h"
#include <ctype.h>
// #include "menu.h"
#include <errno.h>
#include "util.h"
#include "headerMenu.h"
#include "fileHandler.h"
#define ACTIVE_WINDOW (activeWindowPtr % 3)

extern int doMenu();
extern char *methodNameList[];
struct guiWindow windows[3];

static int activeWindowPtr = 0;
static int restMethod_ptr = 0;
void destroy_win(WINDOW *local_win);
void renderTextPadWindow(int aWindowPtr);
void drawGetFileNameWindow(char *fileName);
char *getArgRequestFile(int argc, char *argv[]);

/**************** FUNCTIONS *****************/

char *getArgRequestFile(int argc, char *argv[])
{
	int opt;
	char *fileName = NULL;

	while ((opt = getopt(argc, argv, "f:")) != -1)
	{
		switch (opt)
		{
		case 'f':
			fileName = strdup(optarg);
			log_info("file %s", fileName);
			return fileName;
		default:
			break;

		} // end switch
	}

	if (fileName == NULL)
	{

		fileName = calloc(255, sizeof *fileName);
		if (fileName == NULL)
		{
			log_error("failed to allocate memory to remember save file");
		}
		memcpy(fileName, "./hammock_request.json", strlen("./hammock_request.json"));
	}
	return fileName;
}

// draws box 
WINDOW *drawWindow(int yStart, int xStart, int numLines, int numCols)
{

	log_debug("creating new window");
	WINDOW *windowsPtr = newwin(numLines, numCols, yStart, xStart);
	log_debug("drawing box");
	box(windowsPtr, 0, 0);
	return windowsPtr;
}

int calculateRequiredPadHeight(char *content, int childWidth)
{
	int lengthOfContent = 0;
	int rowCount = 0;
	while (*content != '\0')
	{
		if (*content != '\n')
		{
			lengthOfContent++;
			if (lengthOfContent >= childWidth)
			{
				rowCount++;
				lengthOfContent = 0; // reset the length of content for the next row
			}
		}
		else
		{
			rowCount++;
			lengthOfContent = 0; // reset the length of content for the next row
		}
		content++;
	}
	return rowCount;
}

WINDOW *drawChildWindow(int parentPtr)
{
	log_debug("creating child window for parent %d", parentPtr);

	struct guiWindow parent = windows[parentPtr];
	int windowYPos = 0, windowXPos = 0, windowsXsize = 0, windowsYsize = 0;
	getbegyx(windows[parentPtr].boarderWindowRef, windowYPos, windowXPos);
	log_debug("child widow - parent pos  y=%d, x=%d", windowYPos, windowXPos);

	getmaxyx(windows[parentPtr].boarderWindowRef, windowsYsize, windowsXsize);
	log_debug("child widow - parent size  y=%d, x=%d", windowsYsize, windowsXsize);

	// caclucate the max width of a child window
	int childWidth = windowsXsize - 2; // -2 for the border

	// int lengthOfContent = strlen(parent.content);
	int numberOfLines = calculateRequiredPadHeight(parent.content, childWidth) + 1;
	log_info("calculated pad lines %d", numberOfLines);

	// int numberOfLines = lengthOfContent / childWidth + 3; // +1 for the last line
	WINDOW *child = newpad(numberOfLines, childWidth);

	if (windows[parentPtr].textWindowRef != NULL)
	{
		destroy_win(windows[parentPtr].textWindowRef);
		parent.textWindowRef = NULL;
	}

	// protect against null pointer
	if (child == NULL)
	{
		log_error("Error creating child window: %s", strerror(errno));
		return NULL;
	}

	if (windows[parentPtr].content != NULL || strlen(windows[parentPtr].content) > 0)
	{
		// wprintw(child, "%s", windows[parentPtr].content);
		// waddstr(child,windows[parentPtr].content);
		waddstr(child,windows[parentPtr].content);
		log_info("printing to window %s",windows[parentPtr].content );
	}

	// create state to remember
	windows[parentPtr].padTextRows = windowYPos + numberOfLines;
	windows[parentPtr].padTextCols = windowXPos + childWidth;
	windows[parentPtr].padTextTotalLines = numberOfLines;
	windows[parentPtr].padTextTotalCols = childWidth;
	return child;
}

void redrawAllWindows(void)
{
	//drawWindow = draw box
	//drawChildWindow = the box that actually gets text

	// -- LEFT window / request body
	log_debug("active window is %d", ACTIVE_WINDOW);
	log_debug("draw left window");
	windows[LEFT].boarderWindowRef = drawWindow(3, 0, LINES - 3, COLS / 2);
	wnoutrefresh(windows[LEFT].boarderWindowRef);
	windows[LEFT].textWindowRef = drawChildWindow(LEFT);

	// -- RIGHT window  / response body
	log_debug("draw right windows");
	windows[RIGHT].boarderWindowRef = drawWindow(3, COLS / 2, LINES - 3, COLS / 2);
	wnoutrefresh(windows[RIGHT].boarderWindowRef);
	windows[RIGHT].textWindowRef = drawChildWindow(RIGHT);

	// -- URL window
	log_debug("draw url window");
	windows[URL].boarderWindowRef = drawWindow(0, 0, 3, COLS);
	mvwprintw(windows[URL].boarderWindowRef, 1, 1, "%s %s",
			  methodNameList[restMethod_ptr % 5],
			  windows[URL].content);
	wnoutrefresh(windows[URL].boarderWindowRef);

	if (ACTIVE_WINDOW == URL)
	{
		renderTextPadWindow(LEFT);
		renderTextPadWindow(RIGHT);

		wmove(windows[ACTIVE_WINDOW].boarderWindowRef, 1,
			  strlen(windows[ACTIVE_WINDOW].content) +
				  2 + strlen(methodNameList[restMethod_ptr % 5]));
		wrefresh(windows[ACTIVE_WINDOW].boarderWindowRef);
	}
	else
	{

		renderTextPadWindow(LEFT);
		renderTextPadWindow(RIGHT);
		renderTextPadWindow(ACTIVE_WINDOW);
	}

	doupdate(); // refresh the screen with the new windows
	return;
}

// render the text and place the cursor at the end of the text
void renderTextPadWindow(int aWindowPtr)
{

	int windowBeginYPos = 0, windowBeginXPos = 0, windowsXsize = 0, windowsYsize = 0;
	getbegyx(windows[aWindowPtr].boarderWindowRef, windowBeginYPos, windowBeginXPos);
	getmaxyx(windows[aWindowPtr].boarderWindowRef, windowsYsize, windowsXsize);

	if (windows[aWindowPtr].padTextTotalLines > windowsYsize)
	{
		wmove(windows[aWindowPtr].textWindowRef,
			  windowsYsize - 3 + windows[aWindowPtr].scrollOffset,
			  0);

		prefresh(windows[aWindowPtr].textWindowRef,
				 windows[aWindowPtr].scrollOffset, 0,	   // start of pad
				 windowBeginYPos + 1, windowBeginXPos + 1, // start of screen
				 windowBeginYPos + windowsYsize - 2,
				 windowBeginXPos + windowsXsize - 1); // end of screen (we want to display the whole pad, so we set the end of the screen to the end of the pad)
	}
	else
	{
		wmove(windows[aWindowPtr].textWindowRef,
			  windows[aWindowPtr].padTextRows,
			  windows[aWindowPtr].padTextCols);

		prefresh(windows[aWindowPtr].textWindowRef,
				 0, 0,
				 windowBeginYPos + 1, windowBeginXPos + 1, // start of screen
				 windows[aWindowPtr].padTextRows,
				 windowBeginXPos + windowsXsize - 1);
	}
}

void appendChar(int newChar, int activeWindowPtr)
{

	int newStrLen;
	char *oldPtr = windows[ACTIVE_WINDOW].content;
	newStrLen = strlen(windows[ACTIVE_WINDOW].content);

	// we are adding wasting 5 bytes here to make sure we dont buffer overrun
	// I'll fix it later
	char *newStr = calloc(newStrLen + 5, sizeof(char));
	windows[ACTIVE_WINDOW].content = memcpy(newStr, oldPtr, newStrLen);
	windows[ACTIVE_WINDOW].content[newStrLen] = (char)newChar;
	free(oldPtr); // free the old pointer
}

void destroy_win(WINDOW *local_win)
{
	/* box(local_win, ' ', ' '); : This won't produce the desired
	 * result of erasing the window. It will leave it's four corners
	 * and so an ugly remnant of window.
	 */
	wborder(local_win, ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ');
	/* The parameters taken are
	 * 1. win: the window on which to operate
	 * 2. ls: character to be used for the left side of the window
	 * 3. rs: character to be used for the right side of the window
	 * 4. ts: character to be used for the top side of the window
	 * 5. bs: character to be used for the bottom side of the window
	 * 6. tl: character to be used for the top left corner of the window
	 * 7. tr: character to be used for the top right corner of the window
	 * 8. bl: character to be used for the bottom left corner of the window
	 * 9. br: character to be used for the bottom right corner of the window
	 */
	wrefresh(local_win);
	delwin(local_win);
}

/****************************** MAIN **********************/
int main(int argc, char *argv[])
{

	// set up logging
	int ch;
	setlocale(LC_ALL, "");
	initscr(); /* start curses mode 		*/
	raw();
	noecho();
	keypad(stdscr, true); /* i need that nifty f1 	*/

	init_file(); // initialize the log file
	// create a valid pointer
	windows[RIGHT].content = calloc(1, sizeof(char));
	windows[RIGHT].scrollOffset = 0;

	windows[LEFT].content = calloc(2, sizeof(char));
	windows[LEFT].scrollOffset = 0;

	windows[URL].content = calloc(2, sizeof(char));
	refresh();
	// draw the initial window
	redrawAllWindows();

	scrollok(windows[RIGHT].boarderWindowRef, true);
	scrollok(windows[LEFT].boarderWindowRef, true);
	scrollok(windows[URL].boarderWindowRef, true);

	// if -f is set use value else set default "hammock_request.json"
	char *fileName;
	fileName = getArgRequestFile(argc, argv);
	// start us  off by printting out a GET instructions
	mvwprintw(windows[ACTIVE_WINDOW].boarderWindowRef, 1, 1, "%s", windows[ACTIVE_WINDOW].content);

	// debug only
	// TODO -- if default hammock+file exists get the http from it
	// windows[URL].content="https://www.google.com";

	// eventLoop
	while (true)
	{

		redrawAllWindows();

		ch = getch();
		if (ch == CTRL('Q'))
			// exit the program loop
			break;
		else if (ch == ERR)
		{
			log_error("Error reading input: %s", strerror(errno));
			// skip the error and keep going
			continue;
		}
		else if (ch == KEY_RESIZE)
		{
			// resize the windows
			log_debug("Resizing windows");
			redrawAllWindows();
		}
		else if (ch == CTRL('C'))
		{ // ctrl C for clear screen
			// I have to rethink this at some point might be a memory leak here
			log_debug("Clearing content");
			memset(windows[ACTIVE_WINDOW].content, '\0', strlen(windows[ACTIVE_WINDOW].content));
			redrawAllWindows();
		}
		else if (ch == ESC)
		{ //  ESC key for menu
			log_debug("menu called");
			int menuChoice = doMenu();

			switch (menuChoice)
			{
			case ACTION_SAVE_FILE:
				drawGetFileNameWindow(fileName);
				saveFile(windows[LEFT].content, windows[RIGHT].content, methodNameList[restMethod_ptr], windows[URL].content, fileName);
				break;
			default:
				break;
			}
			box(windows[LEFT].boarderWindowRef, 0, 0);
			box(windows[RIGHT].boarderWindowRef, 0, 0);
			wrefresh(windows[LEFT].boarderWindowRef);
			wrefresh(windows[RIGHT].boarderWindowRef);
		}
		else if ((ch == KEY_DOWN) && (ACTIVE_WINDOW == URL)) // cycle down
		{
			restMethod_ptr++;
			windows[ACTIVE_WINDOW].boarderWindowRef = drawWindow(0, 0, 3, COLS);
		}
		else if ((ch == KEY_UP) && (ACTIVE_WINDOW == URL)) // cycle up
		{
			// 0 1 2 3 4
			if (restMethod_ptr == 0)
			{
				restMethod_ptr = 4; // cycle back to last method
			}
			else
				restMethod_ptr--; // this will cycle through 0-4
		}
		else if (ch == KEY_UP &&
				 (ACTIVE_WINDOW == RIGHT || ACTIVE_WINDOW == LEFT))
		{
			if (windows[ACTIVE_WINDOW].scrollOffset <= 0)
			{
				continue; // we are already at the top of the window, so we can't scroll up anymore
			}

			windows[ACTIVE_WINDOW].scrollOffset -= 1;
			continue;
		}
		else if (ch == KEY_DOWN &&
				 (ACTIVE_WINDOW == RIGHT || ACTIVE_WINDOW == LEFT))
		{
			// scroll down the right window
			windows[ACTIVE_WINDOW].scrollOffset += 1;
			continue;
		}
		else if (ch == CTRL('\t')) // switch window
		{
			activeWindowPtr++;
		}
		else if (ch == CTRL('l') &&  ACTIVE_WINDOW == URL)
		{
			struct requestResults result;

			drawGetFileNameWindow(fileName);
			result=loadFile(fileName );
			windows[URL].content=result.url;
		}
		else if ((ch == CTRL('e')) || (ch == '\n' && ACTIVE_WINDOW == URL))
		{
			log_trace("Executing REST call: %s", windows[URL].content);
			struct RestResponse restResult = executeRest(windows[URL].content, restMethod_ptr % 5,
														 ContentTypes, windows[LEFT].content);

			windows[RIGHT].content = restResult.responseBody;
			log_trace("REST call executed: %s", restResult.responseBody);
			windows[RIGHT].content = restResult.responseBody;
			mvwprintw(windows[RIGHT].textWindowRef, 1, 2, "%s ", windows[RIGHT].content);
			wrefresh(windows[RIGHT].textWindowRef);
		}
		else if (ch == 127) // what is back space? just del
		{
			unsigned int existingLength = strlen(windows[ACTIVE_WINDOW].content);
			if (existingLength > 0)
			{
				windows[ACTIVE_WINDOW].content[existingLength - 1] = '\0';
			}
		}
		else
		{
			// if the character is not a control character or a newline
			// and we are not in the URL window
			if (ch == '\n' || (!iscntrl(ch)))
			{
				appendChar(ch, activeWindowPtr);
			}
		}
	}

	endwin();		  /* End curses mode		  */
	close_log_file(); // close the log file
	return 0;
}

void drawGetFileNameWindow(char *fileName)
{
	WINDOW *filePathWindow = NULL;
	int ch = -1;
	while ((ch = wgetch(filePathWindow)) != '\n' && ch != KEY_ENTER && ch != ESC)
	{
		if (filePathWindow != NULL)
			werase(filePathWindow);

		int fileNameLength = strlen(fileName);

		if (ch == KEY_BACKSPACE || ch == 8 || ch == 127 || ch == KEY_DC)
		{
			if (fileNameLength > 0)
			{
				fileName[--fileNameLength] = '\0';
			}
		}
		else if (ch >= 32 && ch < 126 && fileNameLength < 254)
		{
			if (fileNameLength >= 254)
			{
				char *tmp = calloc(fileNameLength + 2, sizeof *tmp);
				strcpy(tmp, fileName);
				fileName = tmp;
			}

			fileName[fileNameLength++] = (char)ch;
			fileName[fileNameLength] = '\0';
		}

		filePathWindow = drawWindow(4, 0, 3, COLS - 1);
		mvwprintw(filePathWindow, 1, 1, "%s", fileName);
		wmove(filePathWindow, 1, fileNameLength + 1);
		wrefresh(filePathWindow);
	}
}