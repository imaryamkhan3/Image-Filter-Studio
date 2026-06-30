# Image Filter Studio

CS1004 OOP Semester Project — NUCES

A console based C++ program that loads a real image (jpg/png), lets you apply filters to it, and saves the result as a new image file.

## What it does

There are two types of users, Admin and Customer.

Admin login is hardcoded in the code, no registration needed for admin. Admin can enable/disable filters, view/block/delete customers, and view all sessions.

Customer has to register first (CNIC, password, gender etc, all validated), then can login, load an image, pick filters one by one to build a pipeline, apply them, and save the output. After each filter an ASCII preview shows in the console so you can see what's happening.

Everything is saved in plain text files:
- customers.txt — all registered customers
- catalog.txt — list of filters and whether they're enabled
- sessions.txt — log of every completed session
- blocked_cnics.txt — banned CNICs so they can't register again

## Files in this folder

- stb_image.h and stb_image_write.h — used to actually read/write jpg/png since C++ has nothing built in for this
- catalog.txt — already has the 10 filters listed
- customers.txt, sessions.txt, blocked_cnics.txt — fill up as the program runs

## How to run

```
g++ *.cpp -o project
./project
```

## Admin login

```
CNIC: 0000000000000
Password: Admin1234
```

## Filters

10 filters total, three categories: pixel transform (grayscale, invert, brightness, contrast, red/green/blue channel), spatial (box blur), geometric (flip horizontal/vertical).

Box blur is the only one that works on a copy of the image instead of modifying it directly, otherwise already-blurred pixels would mess up the calculation for their neighbours.

## Classes

Pixel and Image are the core data classes. Image stores a 2D dynamic array of Pixel objects (Pixel**), has a deep copy constructor and destructor, and implements two interfaces — Saveable and Display — which is where the multiple inheritance comes from.

Filter is an abstract base class, all 10 filters inherit from it and override apply(). FilterSession holds the image and the filter pipeline and is declared a friend of Image.

User is abstract too, Admin and Customer both inherit from it.

Used raw pointers and manual dynamic arrays everywhere instead of vectors (Filter**, Customer**, etc) since that was a project requirement, so had to write my own resize logic instead of just using push_back.

Validator class has all static methods for checking CNIC, password, gender etc. Five file manager classes handle all the reading/writing for their respective text files, with try/catch around the actual file operations.

## Notes

- 3 failed login attempts locks you out and sends you back to the main menu
- CNIC must be exactly 13 digits, password exactly 9 characters with at least 1 uppercase and 1 digit
- output image gets saved as CNIC_timestamp.png (or .jpg if you pick that option)
