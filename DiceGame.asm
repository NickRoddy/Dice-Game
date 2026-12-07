
.386
.model flat,stdcall
.stack 4096
ExitProcess proto,dwExitCode:dword
GetStdHandle PROTO, nStdHandle:DWORD

WriteConsoleA PROTO, 
	hConsoleOutput:DWORD, 
	lpBuffer:PTR BYTE, 
	nNumberOfCharsToWrite:DWORD, 
	lpNumberOfCharsWritten:PTR DWORD, 
	lpReserved:DWORD

ReadConsoleA PROTO, 
	hConsoleInput:DWORD, 
	lpBuffer:PTR BYTE, 
	nNumberOfCharsToRead:DWORD, 
	lpNumberOfCharsRead:PTR DWORD, 
	lpReserved:DWORD
include irvine32.inc

CreateFileA PROTO,
	lpFileName:PTR BYTE,
    dwDesiredAccess:DWORD,
    dwShareMode:DWORD,
    lpSecurityAttributes:DWORD,
    dwCreationDisposition:DWORD,
    dwFlagsAndAttributes:DWORD,
    hTemplateFile:DWORD

CloseHandle PROTO,
    hObject:DWORD

GENERIC_WRITE EQU 40000000h
CREATE_ALWAYS EQU 2
FILE_ATTRIBUTE_NORMAL EQU 80h
INVALID_HANDLE_VALUE EQU -1

.data
	fileName BYTE 60 DUP(0)

	playerName BYTE 50 DUP(0)					; creates a buffer for the player name
	balance DWORD 0								; initializes the balance to zero
	balanceText BYTE 10 DUP(0)					; creates a buffer for the balance text

	hConsoleIn DWORD ?							; creates a handle for the console input
	hConsoleOut DWORD ?							; creates a handle for the console output

	charsRead DWORD 0							; creates a variable to hold the number of characters read
	charsWritten DWORD 0						; creates a variable to hold the number of characters written
	bytesWritten DWORD 0						; creates a variable to hold the number of bytes written
	hFile DWORD ?								; creates a handle for the file
	bytesToWrite DWORD 0						; creates a variable to hold the number of bytes that need to be written

	namePrompt BYTE "Please enter your name: ",0	; creates a message to prompt the user for their name

	


.code

main proc


    invoke GetStdHandle, STD_INPUT_HANDLE  ; Gets the console input 
    mov hConsoleIn, eax

	invoke GetStdHandle, STD_OUTPUT_HANDLE  ; Gets the console output
    mov hConsoleOut, eax

	call DisplayMainMenu

    



	call randomize								; calls the randomize irvine function and initializes the random generator

	GameLoop:									; sets up loop to roll the dice
	mov edx, offset message1					; sets up first roll message
	call writestring							; prints the roll string message
	mov eax, rollnum							; sets up roll number 
	call writedec								; prints the roll number
	mov edx, offset message2					; sets up the first dice message
	call writestring							; prints the first dice message
	mov eax, 6									; initializes the amount of numbers on the die
	call RandomRange							; gives a random number from 0 to 5
	inc eax										; makes the selection 1 to 6 by adding one to it
	mov die1, eax								; sets the number that is randomly generated to be inside of die1
	call writedec								; prints the number that is recieved


	mov edx, offset message3					; sets up the second roll message
	call writestring							; prints the message
	mov eax,6									; initializes the amount of numbers on the die
	call RandomRange							; gives a random number from 0 to 5		
	inc eax										; makes the selection to be 1 to 6 by adding one to the value
	mov die2, eax								; sets the number that is randomly generated to be inside of die2
	call writedec								; prints the number that is recieved

	mov edx, offset message4					; sets up the total message
	call writestring							; prints the total message
	mov eax, die1								; moves the value of the number that was generated inside the first dice
	add eax, die2								; add the value of the number that was generated inside the second dice to the first dice
	mov total, eax								; move the total of both dice inside of total so I can use it later
	mov eax, total								; put the total back into eax so I can print it
	call writedec								; prints the number 
	
	;Jump to YouWin if player rolls 7 or 11 (Still needs to add $10 to total)
	cmp eax, 7									
	je YouWin									
	cmp eax, 11								
	je YouWin

	;Jump to YouLose if player rolls 2,3, or 12 (Still needs to subtract $10 from total)
	cmp eax, 2
	je YouLose
	cmp eax, 3
	je YouLose
	cmp eax, 12
	je YouLose

	;Any other total:
	;1. Print dice results
	;2. Print "PUSH!!" New Total: $xxxx
	;3. Return to game menu
	; I wish we found the pirate token :(


	inc rollnum									; increments the rollnumber by 1
	mov eax, rollnum							; puts the roll number into eax making it able to be compared
	cmp eax, 11									; compares the roll number with 10 (0 -- 10 = 11)
	je YouWin									; if the roll number is equal to 10, jumps to the YouWin label
	call crlf									; creates a line space
	jmp GameLoop								; jmps back to the beginning of the loop

	YouLose:									
		call crlf								; creates a line space
		mov eax, red							; makes the remaining text red
		call SetTextColor						; irvine function that sets the text color
		mov edx, OFFSET loseMessage				; sets the lose message
		call writestring						; prints the lose message
		call crlf								; creates a line space
		mov eax, white							; change color to white
		call SetTextColor						; irvine function that sets the text color
		invoke ExitProcess,0					; ends the session

	YouWin:
		call crlf								; creates a line space
		mov eax, green							; makes the remaining text green
		call SetTextColor						; irvine function that sets the text color
		mov edx, OFFSET winMessage				; sets the win message
		call writestring						; prints the win message
		call crlf								; creates a line space
		mov eax, white							; change color to white 
		call SetTextColor						; irvine function that sets the text color




	invoke ExitProcess,0
main endp

include gameplay.inc
include gameManagement.inc

end main