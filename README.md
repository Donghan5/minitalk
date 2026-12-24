# minitalk

A client that sends a text message to a server using only two UNIX signals, `SIGUSR1` and `SIGUSR2`. 42 project, written in C.

Score: **125/100**

## Build and run

```bash
make          # server and client
make bonus    # server_bonus and client_bonus
```

Start the server, which prints its PID:

```bash
./server
```

Then send a message from another terminal:

```bash
./client <server-pid> "hello"
```

## How it works

- Each character is sent as 8 signals, least significant bit first: `SIGUSR1` is a 1 and `SIGUSR2` is a 0.
- The client waits 1 ms after each signal so the server can process it.
- The server rebuilds each byte and prints it. Because it works on bytes, multi-byte UTF-8 text is transmitted as well.
- A `\0` byte ends the message, and the server prints a newline for it.

The bonus server confirms every bit with a signal, using `sigaction` with `SA_SIGINFO` to find the sender. The bonus client sends the next bit only after that confirmation, so nothing is lost and the speed adapts to the server. It reports an error if the server does not answer within about a second.

## Limitations

- Mandatory version: standard UNIX signals are not queued, so a signal can be lost if the server is too slow. The fixed delay reduces this risk but does not remove it, and lost bits are not detected.
- Mandatory version: the delay limits the speed. 300 characters took about 2.6 seconds on my machine, while the bonus version sent 1,500 characters in 0.16 seconds.
- Two clients sending at the same time are not supported.

## Structure

| Path | Content |
|---|---|
| `srcs/` | Server and client |
| `srcs_bonus/` | Versions with acknowledgement |
| `libft/` | Bundled copy of my C library |
