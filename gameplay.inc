;============================================================
; Gameplay Procedures
; ============================================================
; GameMenu     - Handles player selections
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
	
	



		
	
	
	