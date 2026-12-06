.data

    mainMenu BYTE "Main Menu", 0Dh, 0Ah,		; main menu options
	    "---------", 0Dh, 0Ah,
	    "1. Create a New Game", 0Dh, 0Ah,
	    "2. Load a Saved Game", 0Dh, 0Ah,
	    "3. Quit", 0Dh, 0Ah, 
	    "Enter your choice (1-3):", 0

    menuInput BYTE 10 DUP(0)

    inputError BYTE "ERROR: Invalid User Input",0Dh, 0Ah, 0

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

            ;If user selects Create New Game
            cmp al, '1'             
            je CreateNewGame
            jmp InvalidInput

            InvalidInput:
                INVOKE WriteConsoleA,					
	            hConsoleOut,
			    ADDR inputError,
			    SIZEOF inputError - 1,
			    ADDR charsWritten,
			    0

            RET
        
	DisplayMainMenu ENDP

    CreateNewGame PROC

   
    

    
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

        ; Removes the carriage return and line feed characters from the player name input after pressing Enter, 
        ; ensuring that the player name is properly formatted and does not include any unwanted characters.

        mov eax, charsRead
        sub eax, 2
        mov esi, OFFSET playerName
        add esi, eax
        mov BYTE PTR [esi], 0

    SkipCleanup:

        ; Set starting balance
        mov balance, 100

        ret

    CreateNewGame ENDP


    ;LoadGame PROC
    ;LoadGame ENDP

    ;SaveGame PROC
    ;SaveGame ENDP

    ;QuitGame PROC
    ;QuitGame ENDP