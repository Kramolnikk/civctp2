# Upgrade button for a mixed army

Status: implemented and confirmed by manual testing.

When the entire army is selected, Upgrade is available if at least one of its units is eligible. Clicking it performs the standard mass upgrade of eligible units. Having an ineligible unit in the army no longer hides the command.

## Validation

1. Assemble an army containing upgradeable units and at least one unit with no available upgrade.
2. Select the entire army and check that Upgrade is available.
3. With enough gold, click the button.

Expected: eligible units are upgraded and the others remain unchanged. This mode was confirmed in game together with upgrading one unit and units of one type. Individual selection and Shift-click are described in the [upgrade target selection card](AE-020.md).

`UnitControlPanel::UpdateOrderButtons` updates button availability for mixed armies; the command itself uses the standard mass upgrade.
