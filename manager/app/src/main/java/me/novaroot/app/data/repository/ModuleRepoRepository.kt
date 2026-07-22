package me.novaroot.app.data.repository

import me.novaroot.app.data.model.RepoModule

interface ModuleRepoRepository {
    suspend fun fetchModules(): Result<List<RepoModule>>
}
