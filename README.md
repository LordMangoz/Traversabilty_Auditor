# Traversabilty_Auditor
# Description
An application to audit public routes for their walking accessibilty. Is something obstructing the path, too steep, or otherwise hard to traverse? 

Uses client server design to forward a video stream over to the server for processing.

## Client-Server Design
### Client: 
The client side is responsible for taking a video file or capturing one in the moment to stream over to the server-side for processing. 

The client side sends to the server this following data:
- Geographic data.
- Video Stream compressed with  H.264, and transfered using SRT video transfer protocol.
- Video Timestamp.
- Elevation Change. 

### Server:
The server side establishes a connection with the clients, and processing it using multiple trained machine learning models to find possible accessiblity issues such as: 
- Physical Obstructions
- Potholes/ cracks / uneven walkways 
- No ramp access. 

The server side will finish by generating a report of possible issues to investigate in an audit or otherwise. 

## Dependancies
- OpenCV
- 