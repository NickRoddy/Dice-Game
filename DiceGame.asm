
.386
.model flat,stdcall
.stack 4096
ExitProcess proto,dwExitCode:dword
GetStdHandle PROTO, nStdHandle:DWORD

MessageBoxA PROTO, hWnd:DWORD, lpText:PTR BYTE, lpCaption:PTR BYTE, uType:DWORD
INCLUDELIB user32.lib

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
GENERIC_READ EQU 80000000h
OPEN_EXISTING EQU 3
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
	bytesRead DWORD 0							; creates a variable to hold the number of bytes read
	hFile DWORD ?								; creates a handle for the file
	bytesToWrite DWORD 0						; creates a variable to hold the number of bytes that need to be written

	namePrompt BYTE "Please enter your name: ",0	; creates a message to prompt the user for their name
	
	
	


.code

main proc


    invoke GetStdHandle, STD_INPUT_HANDLE  ; Gets the console input 
    mov hConsoleIn, eax

	invoke GetStdHandle, STD_OUTPUT_HANDLE  ; Gets the console output
    mov hConsoleOut, eax

	call randomize								; calls the randomize irvine function and initializes the random generator

	call DisplayMainMenu

	invoke ExitProcess,0

main endp

StartDiceGame PROC

    mov rollnum, 1

GameLoop:
    call RollDice

    mov eax, total

    cmp eax, 7
    je WinResult

    cmp eax, 11
    je WinResult

    cmp eax, 2
    je LoseResult

    cmp eax, 3
    je LoseResult

    cmp eax, 12
    je LoseResult

    call PushResult
	ret

WinResult:
    call YouWin
    ret

LoseResult:
    call YouLose
    ret

StartDiceGame ENDP

include gameplay.inc
include gameManagement.inc

end main