## Architecture
```
                 TCP Connection
          +---------------------------+
          |                           |
     +----v-----+                +----v-----+
     | Client 1 |                | Client 2 |
     | Player 1 |                | Player 2 |
     +----------+                +----------+
          |                           |
          +-------------+-------------+
                        |
                  +-----v-----+
                  |   SERVER  |
                  |           |
                  | 1. Accept |
                  |    clients|
                  | 2. Collect|
                  |    choices|
                  | 3. Compare|
                  | 4. Declare|
                  |    result |
                  +-----------+
```