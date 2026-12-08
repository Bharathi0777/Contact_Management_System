# Contact Management System - C++

## Compile & Run
g++ contact.cpp -o contact
./contact

## Features
- Add Contact: Name empty ah iruka koodathu, Phone exactly 10 digits, digits mattum
- View All: Sorted by Name (A-Z), neat table la
- Search: Name or Phone, partial match allowed - e.g. "Bha" type panna Bharathi varum
- Delete: Confirmation kekum (y/n), only that contact delete aagum
- File: contacts.txt la save aagum, close panni reopen pannalum contacts irukum

## Sample Run
1. Add Contact -> Bharathi, 9876543210 -> Added!
2. Add Contact -> Phone 123 (invalid) -> Rejected!
3. Search "Bha" -> Found Bharathi
4. Delete Bharathi -> Are you sure? y -> Deleted
5. Exit, Reopen -> Contacts still there (file test)

Made by Bharathi
