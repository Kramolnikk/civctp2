# Highlight checkboxes and fields in Advanced settings

Hover over a setting's name in Advanced to highlight its checkbox or the border of its numeric field. The highlight stays on while the pointer crosses the gap between the label and the control.

- Clicking a checkbox label toggles the setting. Click handling is now more consistent between the label and the checkbox.
- Clicking a numeric field's label moves the caret into the field. Hovering alone preserves the typed value and keyboard focus.

## Verification

On Windows SDL and Linux ARM64 SDL the pointer moved down and back up all 13 visible rows. Only the current row was highlighted in either direction. Leaving the list cleared the highlight.
