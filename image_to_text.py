import os
import subprocess
from PIL import Image 
import pytesseract

pytesseract.pytesseract.tesseract_cmd = r"Tesseract-OCR/tesseract.exe"

print("Enter your file name :")
ip = input()

image_location = ip

image = Image.open(image_location)

x,y = image.size

gray_image = image.convert("L")

text = pytesseract.image_to_boxes(gray_image,config="--psm 6 digits")

boxed_text = text.replace("\x0c", "").strip()

board = [[0,0,0,0,0,0,0,0,0],[0,0,0,0,0,0,0,0,0],[0,0,0,0,0,0,0,0,0],[0,0,0,0,0,0,0,0,0],[0,0,0,0,0,0,0,0,0],[0,0,0,0,0,0,0,0,0],[0,0,0,0,0,0,0,0,0],[0,0,0,0,0,0,0,0,0],[0,0,0,0,0,0,0,0,0],]

for line in boxed_text.splitlines():
    char, x1, y1, x2, y2, a = line.split()
    x1 = int(x1)
    y1 = int(y1)
    col = round(x1/(x/9))
    row = round((y-int(y2))/(y/9))  
    if char>='0' and char<='9':
        board[row][col] = int(char)

print("Your initial board : \n")

for i in range(9):
    for j in range(9):
        if board[i][j]:
            print(board[i][j],end=" ")
        else:
            print("_",end=" ")
    print()
print()

file = open("board.txt","w")

for i in range(9):
    for j in range(9):
        file.write(str(board[i][j]))
        file.write(" ")
    file.write("\n")

# subprocess.call("gcc main.c")
# subprocess.call("./a.exe")