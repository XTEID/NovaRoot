package me.novaroot.app.ui.component.uninstalldialog

import androidx.compose.runtime.Composable
import me.novaroot.app.ui.LocalUiMode
import me.novaroot.app.ui.UiMode

@Composable
fun UninstallDialog(
    show: Boolean,
    onDismissRequest: () -> Unit
) {
    when (LocalUiMode.current) {
        UiMode.Miuix -> UninstallDialogMiuix(show, onDismissRequest)
        UiMode.Material -> UninstallDialogMaterial(show, onDismissRequest)
    }
}
