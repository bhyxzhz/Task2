# Task 2 - Text Justification

## Description

Given an array of strings words and a width maxWidth, format the text
such that each line has exactly maxWidth characters and is fully (left and right)
justified.

You should pack your words in a greedy approach; that is, pack as many words as
possible in each line. Pad extra spaces ' ' when necessary so that each line has
exactly maxWidth characters.

Extra spaces between words should be distributed as evenly as possible. If the number
of spaces on a line does not divide evenly between words, the empty slots on the left
will be assigned more spaces than those on the right.

The last line of text should be left-justified, and no extra space should be inserted
between words.

The output should be an array of strings, of justified lines of text.

> [!NOTE]
> A word is defined as a character sequence consisting of non-space characters only.  
> Each word's length is guaranteed to be greater than 0 and not exceed maxWidth.  
> The input array words contains at least one word.

## Input

You will have to pass 2 named parameters to the program:
- words: an array of words that are to be turned into a justified text block
- maxWidth: a maximum width of the text block

As an output, your program should return an array of sentances that forms the paragraph.

> [!NOTE]
> To score the most points, think of edge cases.
> For example, what if one of the words is empty.

## Usage

```bash
# C++
./Task2/build/Main <max_width> <words>

# Python
python main.py <max_width> <words>
```

## Output

You will have to pass 2 named parameters to the program:
- max_width: a maximum width of the text block
- words: an array of words that are to be turned into a justified text block

As an output, your program should return an array of sentances that forms the paragraph.

> [!NOTE]
> To score the most points, think of edge cases.

## Example test cases

### Example 1

Input:
```
16 '["This", "is", "an", "example", "of", "text", "justification."]'
```

Output:
```
[
    "This    is    an",
    "example  of text",
    "justification.  "
]
```

### Example 2

Input:
```
16 '["What", "must", "be", "acknowledgment", "shall", "be"]'
```

Output:
```
[
    "What   must   be",
    "acknowledgment  ",
    "shall be        "
]
```

> [!NOTE]
> Explanation: Note that the last line is "shall be    " instead of "shall     be",
> because the last line must be left-justified instead of fully-justified.
> Note that the second line is also left-justified because it contains only one word.

### Example 3

Input:
```
20 '["Science", "is", "what", "we", "understand", "well", "enough", "to", "explain", "to", "a", "computer.", "Art", "is", "everything", "else", "we", "do"]'
```

Output:
```
[
    "Science  is  what we",
    "understand      well",
    "enough to explain to",
    "a  computer.  Art is",
    "everything  else  we",
    "do                  "
]
```
