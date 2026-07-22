package me.novaroot.app.ui.component

import androidx.compose.runtime.Composable
import me.novaroot.app.Natives

@Composable
fun NovaIsValid(
    content: @Composable () -> Unit
) {
    val isManager = Natives.isManager
    val novaVersion = if (isManager) Natives.version else null

    if (novaVersion != null) {
        content()
    }
}
