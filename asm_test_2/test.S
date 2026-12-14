main:
	lui  a2,0x10000       # a2 = 0x10000000 (CharOut)
	addi a1,zero,'O'      # a1 = code ASCII de 'O'
	sb   a1,0(a2)         # l'afficher
	addi a1,zero,'K'
	sb   a1,0(a2)
	addi a1,zero,'\n'
	sb   a1,0(a2)
	ebreak           
