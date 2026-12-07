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

	loseMessage BYTE "Sorry, you lose!!",0		; creates message
	winMessage byte "You Win!!",0				; creates message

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


		RET 
	RollDice ENDP



	YouWin PROC

		call crlf								; creates a line space
		mov eax, green							; makes the remaining text green
		call SetTextColor						; irvine function that sets the text color
		mov edx, OFFSET winMessage				; sets the win message
		call writestring						; prints the win message
		call crlf								; creates a line space
		mov eax, white							; change color to white 
		call SetTextColor						; irvine function that sets the text color

		RET 
	YouWin ENDP

	YouLose PROC

		call crlf								; creates a line space
		mov eax, red							; makes the remaining text red
		call SetTextColor						; irvine function that sets the text color
		mov edx, OFFSET loseMessage				; sets the lose message
		call writestring						; prints the lose message
		call crlf								; creates a line space
		mov eax, white							; change color to white
		call SetTextColor						; irvine function that sets the text color
		;invoke ExitProcess,0					; ends the session

		RET
	YouLose ENDP

	



		
	
	
	