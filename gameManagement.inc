.data
    
; Main menu for DisplayMainMenu
    mainMenu BYTE "Main Menu", 0Dh, 0Ah,		
	    "---------", 0Dh, 0Ah,
	    "1. Create a New Game", 0Dh, 0Ah,
	    "2. Load a Saved Game", 0Dh, 0Ah,
	    "3. Quit", 0Dh, 0Ah, 
	    "Enter your choice (1-3):", 0

    menuInput BYTE 10 DUP(0)

    
    ; In game menu for 
        gameMenu BYTE "Game Menu", 0Dh, 0Ah,    ; game menu options
        "---------", 0Dh, 0Ah,
        "1. Roll Dice", 0Dh, 0Ah,
        "2. Save Game", 0Dh, 0Ah,
        "Enter your choice (1-2): ", 0

    gameMenuInput BYTE 10 DUP(0)
    balanceLabel BYTE "Current Balance: $", 0

    ; Menu for QuitGame confirmation
    quitGameMessage BYTE "Are you sure you want to Quit?", 0Dh, 0Ah,
    "Yes - Enter Y", 0Dh, 0Ah,
    "No - Enter N", 0Dh, 0Ah,
    "Y/N?:",0

    quitInput BYTE 10 DUP(0)

    ;error messages 

    invalidMainMenuInputMsg BYTE "Invalid input. Please enter 1, 2, or 3.",0Dh, 0Ah, 0

    invalidQuitMessage BYTE "Invalid input. Please enter Y or N.",0

	invalidInputTitle BYTE "Invalid Input",0

    loadError BYTE "ERROR: No saved game found.",0Dh,0Ah,0

    invalidGameInputMessage BYTE "Invalid input. Please enter 1 or 2.",0

    duplicateNameMsg BYTE "A saved game with this name already exists. Please enter a different name.",0
.code
    
    DisplayMainMenu proc 

		
        INVOKE WriteConsoleA,					; write main menu to console
	        hConsoleOut,
			ADDR mainMenu,
			SIZEOF mainMenu - 1,
			ADDR charsWritten,
			0 
	
        INVOKE ReadConsoleA,                    ; read user input
            hConsoleIn, 
            ADDR menuInput, 
            9, 
            ADDR charsRead, 
            0
        
            mov al, menuInput               

                                                ; If user selects Create New Game
            cmp al, '1'             
            je CreateNewGameOption

            cmp al, '2'
            je LoadGameOption

            cmp al, '3'
            je QuitGame
                                                ; If user selects Load Saved Game
            jmp InvalidInput

            CreateNewGameOption:
                call CreateNewGame
                ret

            LoadGameOption:
                call LoadGame
                ret

            InvalidInput:
                INVOKE MessageBoxA,
                0,
                ADDR invalidMainMenuInputMsg,
                ADDR invalidInputTitle,
                30h

                jmp DisplayMainMenu
            
        
	DisplayMainMenu ENDP

DisplayGameMenu PROC

 
    mov rollnum, 1                              ; Resets roll counter when starting a game session

GameMenuLoop:


 INVOKE WriteConsoleA,
        hConsoleOut,
        ADDR balanceLabel,
        SIZEOF balanceLabel - 1,
        ADDR charsWritten,
        0

    mov eax, balance
    call WriteDec
    call Crlf

    INVOKE WriteConsoleA,
        hConsoleOut,
        ADDR gameMenu,
        SIZEOF gameMenu - 1,
        ADDR charsWritten,
        0
    

    INVOKE ReadConsoleA,
        hConsoleIn,
        ADDR gameMenuInput,
        9,
        ADDR charsRead,
        0

    mov al, gameMenuInput

    cmp al, '1'
    je RollDiceOption

    cmp al, '2'
    je SavePlayerGame


    jmp InvalidGameInput

RollDiceOption:
    call StartDiceGame
    cmp eax, 1
    je PlayerIsBroke
    jmp GameMenuLoop

SavePlayerGame:
    call SaveGame
    call DisplayMainMenu
    ret

InvalidGameInput: 
    INVOKE MessageBoxA,
        0,
        ADDR invalidGameInputMessage,
        ADDR invalidInputTitle,
        30h

    jmp GameMenuLoop

PlayerIsBroke:
    call DisplayMainMenu
    ret

DisplayGameMenu ENDP

    CreateNewGame PROC

   
    NameInputLoop:

    
        invoke WriteConsoleA, 
        hConsoleOut, 
        ADDR namePrompt,
        SIZEOF namePrompt - 1, 
        ADDR charsWritten, 0
                                               
        ; Displays the player name prompt message
    



        invoke ReadConsoleA, 
        hConsoleIn, 
        ADDR playerName, 
        49, 
        ADDR charsRead, 
        0 
                        
        ; Reads the player name input from the user and stores it in the playerName variable

    
        cmp charsRead, 2
        jb SkipCleanup

        ; Removes the carriage return and line feed characters from the player name input after pressing Enter 
        ; ensuring that the player name is properly formatted and does not include any unwanted characters.

        mov eax, charsRead
        sub eax, 2
        mov esi, OFFSET playerName
        add esi, eax
        mov BYTE PTR [esi], 0

    SkipCleanup:

        mov esi, OFFSET playerName
        mov edi, OFFSET fileName

        CopyNewName:
            mov al, BYTE PTR [esi]
            cmp al, 0
            je AppendNewExtension

            mov BYTE PTR [edi], al
            inc esi
            inc edi
            jmp CopyNewName

        AppendNewExtension:
            mov BYTE PTR [edi], '.'
            inc edi

            mov BYTE PTR [edi], 't'
            inc edi

            mov BYTE PTR [edi], 'x'
            inc edi

            mov BYTE PTR [edi], 't'
            inc edi

            mov BYTE PTR [edi], 0

            ; Check whether a saved game already exists
            INVOKE CreateFileA, ADDR fileName, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0

            cmp eax, INVALID_HANDLE_VALUE
            je NameAvailable

            ; Close existing file and display duplicate name error
            INVOKE CloseHandle, eax

            INVOKE MessageBoxA,
                0,
                ADDR duplicateNameMsg,
                ADDR invalidInputTitle,
                30h

            jmp NameInputLoop

        NameAvailable:
            mov balance, 100

            call DisplayGameMenu
            ret

CreateNewGame ENDP

 


    LoadGame PROC

    INVOKE WriteConsoleA,
        hConsoleOut,
        ADDR namePrompt,
        SIZEOF namePrompt - 1,
        ADDR charsWritten,
        0

    INVOKE ReadConsoleA,
        hConsoleIn,
        ADDR playerName,
        49,
        ADDR charsRead,
        0

   
    cmp charsRead, 2
    jb LoadNameCleanup

    mov eax, charsRead
    sub eax, 2
    mov esi, OFFSET playerName
    add esi, eax
    mov BYTE PTR [esi], 0

LoadNameCleanup:

    mov esi, OFFSET playerName
    mov edi, OFFSET fileName

CopyLoadName:
    mov al, [esi]
    mov [edi], al

    cmp al, 0
    je AppendLoadExtension

    inc esi
    inc edi
    jmp CopyLoadName

AppendLoadExtension:
    mov BYTE PTR [edi], '.'
    inc edi

    mov BYTE PTR [edi], 't'
    inc edi

    mov BYTE PTR [edi], 'x'
    inc edi

    mov BYTE PTR [edi], 't'
    inc edi

    mov BYTE PTR [edi], 0

    INVOKE CreateFileA, ADDR fileName, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0

    cmp eax, INVALID_HANDLE_VALUE
    je LoadGameFailed

    mov hFile, eax

    INVOKE ReadFile,
        hFile,
        ADDR balanceText,
        SIZEOF balanceText - 1,
        ADDR bytesRead,
        0

    mov eax, bytesRead
    mov BYTE PTR [balanceText+eax], 0

    INVOKE CloseHandle, hFile

    mov esi, OFFSET balanceText
    mov eax, 0

ConvertBalance:
    movzx ebx, BYTE PTR [esi]

    cmp ebx, 0
    je BalanceConverted

    imul eax, 10
    sub ebx, '0'
    add eax, ebx

    inc esi
    jmp ConvertBalance

BalanceConverted:
    mov balance, eax

    call DisplayGameMenu
    ret

LoadGameFailed:
    INVOKE MessageBoxA,
        0,
        ADDR loadError,
        ADDR invalidInputTitle,
        30h
            

    jmp LoadGame

LoadGame ENDP

    SaveGame PROC

        mov esi, OFFSET playerName
        mov edi, OFFSET fileName

        ; initializes esi and edi to be the sections that the player's name and the file's name will be worked on

    CopyName:
        mov al, BYTE PTR [esi]
        cmp al, 0
        je NameFinished
        mov BYTE PTR [edi], al

        add esi, 1
        add edi, 1

        jmp CopyName

        ; compares the first part of playerName to 0 and if it is, then the name is at the end

        ; if it's not then the name of the file will be pointed to the beginning of the player name until it equals 0

    NameFinished:

        mov al, '.'
        mov BYTE PTR [edi], al
        add edi, 1

        mov al, 't'
        mov BYTE PTR [edi], al
        add edi, 1

        mov al, 'x'
        mov BYTE PTR [edi], al
        add edi, 1

        mov al, 't'
        mov BYTE PTR [edi], al
        add edi, 1

        mov al, 0
        mov BYTE PTR [edi], al

        ; appends .txt to the end of the filename to make it a .txt file

        INVOKE CreateFileA, ADDR fileName, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0

        ; created the file and windows returns it in eax

    cmp eax, INVALID_HANDLE_VALUE
    je SaveFinished

    mov hFile, eax

        ; checking to see if the operation succeeded

       

    mov eax, balance
    mov ebx, 10

    ; moves the balance into eax and intializes the divisor

    mov edi, OFFSET balanceText
    add edi, 9

    ; moves into edi the amount the balance can be and goes to the end to work right to left


    mov BYTE PTR [edi], 0
    sub edi, 1

    ; it moves to the null terminator so we subtract 1 to go to the end of the balance

    cmp eax, 0
    jne ConvertLoop

    mov BYTE PTR [edi], '0'
    sub edi, 1
    jmp ConversionFinished

    ; compares the balance to 0 which would be the end of the balance, it it isn't 0 then the loop goes over again

    ConvertLoop:
        mov edx, 0
        div ebx

        add edx, 48
        mov BYTE PTR [edi], dl
        sub edi, 1

        cmp eax, 0
        jne ConvertLoop

    ConversionFinished:

    ; this converts the balance into ascii characters so they can be stored as the actual balance and not unreadable numbers

    mov esi, edi
    add esi, 1      
    
    ; we add one because the loop stops one before the first number of the balance to check to see if it is 0 or not

    mov eax, OFFSET balanceText
    add eax, 9
    sub eax, esi

    mov bytesToWrite, eax


    ; makes esi point to the beginning of balance

    INVOKE WriteFile,
        hFile,
        esi,
        bytesToWrite,
        ADDR bytesWritten,
        0

    INVOKE CloseHandle, hFile

    SaveFinished:
        ret

    SaveGame ENDP

    ;If the user selects quit
    QuitGame PROC

        INVOKE WriteConsoleA,					;
	        hConsoleOut,
			ADDR quitGameMessage,
			SIZEOF quitGameMessage - 1,
			ADDR charsWritten,
			0 

        INVOKE ReadConsoleA,                    ; read user input
            hConsoleIn, 
            ADDR quitInput, 
            9, 
            ADDR charsRead, 
            0

        mov al, quitInput
        
        ;Check user input
        cmp al, 'Y'
        je confirmQuit
        cmp al, 'y'
        je confirmQuit

        cmp al, 'N'
        je DisplayMainMenu
        cmp al, 'n'
        je DisplayMainMenu

        jmp InvalidQuitInput                   ; jump to invalid input popup if user does not enter y or n 


        ;Loop to have the user confirm before quitting the program
        confirmQuit:
            RET 
            invoke ExitProcess,0
        
         ;Display error pop up and return to confirmation screen if input is invalid
        InvalidQuitInput: 
            INVOKE MessageBoxA,
            0,
            ADDR invalidQuitMessage,
            ADDR invalidInputTitle,
            30h
        call CRLF
        jmp QuitGame
        
    QuitGame ENDP