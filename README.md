🖼️ Image Steganography using LSB Technique

A C-based application that securely hides secret files inside 24-bit BMP images using the Least Significant Bit (LSB) steganography technique. The project also supports decoding the hidden data back into its original file.

📋 Table of Contents
About the Project
Features
Working Principle
Project Structure
Encoding Process
Decoding Process
Supported File Types
How to Build and Run
Sample Execution
Skills Demonstrated
Author
License
📖 About the Project

Image Steganography is the technique of hiding secret information inside digital images without visibly altering the image.

This project implements LSB (Least Significant Bit) Steganography in C, where each bit of the secret file is embedded into the least significant bit of the BMP image pixels.

The application supports both:

Encoding a secret file into a BMP image
Decoding the hidden file from the stego image

To verify that an image actually contains hidden data, a predefined magic string (#*) is encoded before the secret file. During decoding, this magic string is checked before extracting the hidden information.

✨ Features
LSB Image Steganography
Supports Encoding and Decoding
BMP Image Support
Magic String Verification
Secret File Extension Storage
Secret File Size Storage
Automatic Output File Generation
Capacity Checking before Encoding
Command Line Interface
🏗️ Working Principle
             Source BMP Image
                     │
                     ▼
          Read BMP Header (54 Bytes)
                     │
                     ▼
          Embed Magic String (#*)
                     │
                     ▼
      Embed Secret File Extension
                     │
                     ▼
         Embed Secret File Size
                     │
                     ▼
         Embed Secret File Data
                     │
                     ▼
            Generate Stego Image
📁 Project Structure
Image-Steganography/

├── encode.c
├── encode.h
├── decode.c
├── decode.h
├── common.h
├── types.h
├── test_encode.c
├── Makefile
├── README.md
🔐 Encoding Process
Validate command-line arguments.
Open the source BMP image.
Open the secret file.
Check whether the image has sufficient capacity.
Copy the BMP header.
Encode the magic string.
Encode the secret file extension.
Encode the secret file size.
Encode the secret file contents.
Copy the remaining image data.
🔓 Decoding Process
Open the stego image.
Skip the BMP header.
Decode the magic string.
Verify the magic string.
Decode the secret file extension.
Decode the secret file size.
Decode the secret file data.
Generate the original output file.
📄 Supported File Types
BMP Image (.bmp)
Text File (.txt)
C Source File (.c)
Shell Script (.sh)
🛠️ How to Build and Run
Compile
gcc *.c -o stego
Encode
./stego -e source.bmp secret.txt output.bmp

If the output image name is not specified, the application creates:

default.bmp
Decode
./stego -d output.bmp decoded_file
📺 Sample Execution
Encoding
File opened successfully
Storage capacity checked
Header copied successfully
Magic String encoded successfully
Encoded secret file extension
Encoded secret file size
Encoded secret file data
Encoding process completed successfully
Decoding
Decoded Magic String : #*
Magic String Verified
Decoded Secret File Extension
Decoded Secret File Size
Decoded Secret File Data
Decoding process completed successfully
💡 Skills Demonstrated
C Programming
File Handling
Bit Manipulation
LSB Steganography
BMP File Format
Command Line Programming
Data Encoding & Decoding
Memory Management
Binary File Processing
👨‍💻 Author

Name: Abinand V Nair

Program: Emertxe Embedded Systems Training

Date: November 2025

📄 License

This project was developed as part of the Emertxe Information Technologies Embedded Systems Training Program.

⭐ If you found this project useful, consider giving it a Star ⭐ on GitHub.
