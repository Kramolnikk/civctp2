# Keyboard navigation in load and save dialogs

In the load dialog, Up/Down select the adjacent row in the directory or save list that has keyboard focus. Selection stops at the boundaries, and scrolling keeps the selected row visible.

Tab switches focus between the two lists in both load and save modes. Arrow-key navigation is added for load mode.

## Usage

1. Open the load dialog and select a directory.
2. Press Tab to focus the save list.
3. Select a save with Up/Down.
4. Load the selected game.

## Cause and change

The list checked a different kind of focus from the one assigned by a click. The window now handles navigation keys directly. Row selection still updates the preview and Load button.

## Verification

Keyboard control was confirmed by manual testing. Directory selection, Tab, arrow keys, scrolling through a long list and loading the selected game were also checked through the key handler.
