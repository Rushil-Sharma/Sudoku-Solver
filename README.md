# My sudoku solver 
## How to run
You need to paste a png file in the same folder as your image_to_text.py and main.c 

(OR)

you can just use the test.png 

Then you need to paste this exact command into your terminal in your current directory
<pre> ```python image_to_text.py ; gcc main.c ; ./a.exe``` </pre>

After it runs, you should enter a valid .png image as a file name (or else it will give an error)

Then you will get a initial board then the solver solve it.

## How it works
The function of the .py file is obvious by it's name. It converts the picture to a grid type element and stores it in a text file.

Then the main.c reads this text file and solves it by a recursive brute force approach by trying and testing all combinations until one 
satisfies all conditions.

## Picture for reference :
![Image for reference](screenshot.png)