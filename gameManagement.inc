CreateNewGame PROC

   
    invoke GetStdHandle, STD_OUTPUT_HANDLE  ; Gets the console output
    mov hConsoleOut, eax

    
    invoke WriteConsoleA, 
    hConsoleOut, 
    ADDR namePrompt,
    SIZEOF namePrompt - 1, 
    ADDR charsWritten, 0
                                           ; Displays the player name prompt message
    
    invoke GetStdHandle, STD_INPUT_HANDLE  ; Gets the console input 
    mov hConsoleIn, eax

    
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