;============================================================
; Gameplay Procedures
; ============================================================
; RollDice     - Rolls two dice, calculates and displays total
; EvaluateRoll - Determines win, loss or push
; YouWin       - Increases balance and displays winning message
; YouLose      - Decreases balance and displays losing message
; ============================================================

.data

	
	message1 byte "Roll #: ",0					; creates message
	message2 byte "	 Die #1: ",0				; creates message
	message3 byte "	 Die #2: ",0				; creates message
	message4 byte "	 Total: ",0					; creates message

	loseMessage BYTE "Sorry, you lose!! ",0		; creates message
	winMessage byte "You Win!! ",0				; creates message
	pushMessage BYTE "PUSH!! ",0					; creates message
	newTotalMessage BYTE "New Total: $", 0		; creates message
	brokeMessage BYTE "You're Broke! Returning to Main Menu...", 0Dh, 0Ah, 0	; creates message

	die1 dword 0								; Initializes die1 to zero
	die2 dword 0								; Initialized die2 to zero				
	total dword 0								; Initializes total to zero

	rollnum DWORD 1								; sets the rollnumber counter to 1

	

.code
	
	RollDice PROC
		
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
	
		
		;Any other total:
		;1. Print dice results
		;2. Print "PUSH!!" New Total: $xxxx
		;3. Return to game menu
		; I wish we found the pirate token :(


		call crlf									; creates a line space

		inc rollnum									; increment dice roll counter before returning
		RET 
	RollDice ENDP



	YouWin PROC

    add balance, 10                         ; adds $10 to the player's balance

    call crlf
    mov eax, green
    call SetTextColor

    mov edx, OFFSET winMessage
    call writestring

    mov edx, OFFSET newTotalMessage
    call writestring

    mov eax, balance
    call writedec
    call crlf

    mov eax, white
    call SetTextColor

	mov eax, 0								; prevents the game from incorrectly detecting bankruptcy

    RET

YouWin ENDP

	YouLose PROC

    sub balance, 10                         ; subtracts $10 from the player's balance

    call crlf
    mov eax, red
    call SetTextColor

    mov edx, OFFSET loseMessage
    call writestring

    mov edx, OFFSET newTotalMessage
    call writestring

    mov eax, balance
    call WriteInt
    call crlf

    cmp balance, 0
    jle PlayerBroke

    mov eax, white
    call SetTextColor

	mov eax, 0								; prevents the game from incorrectly detecting bankruptcy
    RET

PlayerBroke:
    mov edx, OFFSET brokeMessage
    call writestring

    mov eax, white
    call SetTextColor

    mov eax, 1
    RET

YouLose ENDP

PushResult PROC

    call Crlf

    mov eax, yellow
    call SetTextColor

    mov edx, OFFSET pushMessage
    call writestring

    mov edx, OFFSET newTotalMessage
    call writestring

    mov eax, balance
    call WriteDec
    call Crlf

    mov eax, white
    call SetTextColor

    RET

PushResult ENDP

	



		
	
	
	