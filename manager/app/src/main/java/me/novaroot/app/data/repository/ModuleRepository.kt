package me.novaroot.app.data.repository

import me.novaroot.app.data.model.Module
import me.novaroot.app.data.model.ModuleUpdateInfo

interface ModuleRepository {
    suspend fun getModules(): Result<List<Module>>
    suspend fun checkUpdate(module: Module): Result<ModuleUpdateInfo>
}
