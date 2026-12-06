## Run

Build the application with `make`, then launch it:

```sh
./bin/hammock [-f <file>]
```

`-f <file>` sets the request filename used by the load and save actions. It does not load the file automatically at startup. Without `-f`, the filename defaults to `./hammock_request.json`.

The terminal must support the xterm capabilities expected by ncurses.

## Interface

The full-screen interface has three windows:

- `URL` at the top contains the request URL and selected HTTP method.
- `LEFT` contains the request content passed to the REST client.
- `RIGHT` displays the response body.

The active window cycles in this order: `URL`, `LEFT`, `RIGHT`. Printable characters are appended to the active window. Backspace removes the final byte from the active content, which can split a multibyte UTF-8 character. `Ctrl+C` clears the active window's content.

## Keyboard Controls

| Key | Behavior |
| --- | --- |
| `Tab` | Cycle the active window: URL, LEFT, RIGHT. |
| `Up` / `Down` in `URL` | Cycle through the HTTP methods. |
| `Enter` in `URL` or `Ctrl+E` | Execute the REST request using the current URL, method, and LEFT content. |
| `Up` / `Down` in `LEFT` or `RIGHT` | Scroll the text pad vertically. |
| `Backspace` (key code 127) | Remove the final byte from the active content. |
| `Ctrl+C` | Clear the active window's content. |
| `Esc` | Open the application menu. |
| `Ctrl+L` in `URL` | Attempt to load the request file selected by the filename prompt; the current implementation restores only its URL into the URL window. |
| `Ctrl+Q` | Exit the application. |

## Menu and Request Files

Press `Esc` to open the menu. Use `Up` and `Down` to choose an item, `Enter` to select it, or `Esc` to close the menu. The menu lists `request header`, `save file`, `exit menu`, and `quit all`; currently, only `save file` is connected to an action in the main event loop. Selecting the other items currently has no effect after the menu closes.

Selecting `save file` attempts to write the request content, response body, method, and URL as JSON to the selected filename. `Ctrl+L` in the URL window attempts to read that file, but currently assigns only the saved URL to the interface; it does not restore the request, response, or method.

The current filename prompt implementation calls `wgetch()` before its input window has been created. Consequently, loading and saving through the prompt may fail; this is a known limitation of the current GUI behavior.
