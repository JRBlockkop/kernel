# FileSystem

The kernel uses it own filesystem. It has a base like 0x4000.

It starts with a 2 Bytes Number to tell how many files are stored.

Then it repeates in FilePointer's:

## FilePointer

definition of a FilePointer

| ByteLenght  | Description        |
| :---        | :----------------: |
| 1 Byte      | Lenght of filename |
| n Bytes     | Filename           |
| 2 Bytes     | User Identifier    |
| 2 Bytes     | Group Identifier   |
| 4 Bytes     | Address relative   |
| 4 Bytes     | File Size          |
