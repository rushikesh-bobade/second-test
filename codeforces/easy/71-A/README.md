# Way Too Long Words

![Difficulty](https://img.shields.io/badge/Difficulty-Easy-green) ![Rating](https://img.shields.io/badge/Rating-*800-blue) ![Contest](https://img.shields.io/badge/Contest-Codeforces%20Beta%20Round%2065%20(Div.%202)-orange)

## Problem

A. Way Too Long Words
time limit per test1 second
memory limit per test256 megabytes

Sometimes some words like "localization" or "internationalization" are so long that writing them many times in one text is quite tiresome.

Let's consider a word too long, if its length is strictly more than 10 characters. All too long words should be replaced with a special abbreviation.

This abbreviation is made like this: we write down the first and the last letter of a word and between them we write the number of letters between the first and the last letters. That number is in decimal system and doesn't contain any leading zeroes.

Thus, "localization" will be spelt as "l10n", and "internationalization» will be spelt as "i18n".

You are suggested to automatize the process of changing the words with abbreviations. At that all too long words should be replaced by the abbreviation and the words that are not too long should not undergo any changes.

Input

The first line contains an integer  *n*  (1 ≤  *n*  ≤ 100). Each of the following  *n*  lines contains one word. All the words consist of lowercase Latin letters and possess the lengths of from 1 to 100 characters.

Output

Print  *n*  lines. The  *i* -th line should contain the result of replacing of the  *i* -th word from the input data.

Examples
input

```
4
word
localization
internationalization
pneumonoultramicroscopicsilicovolcanoconiosis

```

output

```
word
l10n
i18n
p43s

```

## Solution

**Language:** Java  
**Runtime:** 0 ms  
**Memory:** 0 KB  
**Submitted:** 2026-11-28T13:34:59.223Z  

```java
import java.util.Scanner;

public class Main {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();

        while (n-- > 0) {
            String word = sc.next();

            if (word.length() > 10) {
                System.out.println(
                    word.charAt(0) +
                    String.valueOf(word.length() - 2) +
                    word.charAt(word.length() - 1)
                );
            } else {
                System.out.println(word);
            }
        }

        sc.close();
    }
}

```

---

[View on Codeforces](https://codeforces.com/problemset/status?my=on)