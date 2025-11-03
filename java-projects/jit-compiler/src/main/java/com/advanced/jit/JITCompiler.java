package com.advanced.jit;

import java.util.HashMap;
import java.util.Map;

/**
 * JIT Compiler with method compilation and caching
 */
public class JITCompiler {
    private final Map<String, CompiledMethod> cache;
    private int compileCount = 0;
    
    public JITCompiler() {
        this.cache = new HashMap<>();
    }
    
    public CompiledMethod compile(String methodId, AST ast) {
        // Check cache
        CompiledMethod cached = cache.get(methodId);
        if (cached != null) {
            return cached;
        }
        
        // Compile (simulated)
        System.out.println("JIT Compiling: " + methodId);
        compileCount++;
        
        CompiledMethod method = new CompiledMethod(methodId, ast);
        cache.put(methodId, method);
        
        return method;
    }
    
    public int getCompileCount() {
        return compileCount;
    }
    
    public int getCacheSize() {
        return cache.size();
    }
    
    public static class CompiledMethod {
        private final String id;
        private final AST ast;
        
        public CompiledMethod(String id, AST ast) {
            this.id = id;
            this.ast = ast;
        }
        
        public int invoke() {
            return ast.evaluate();
        }
        
        public String getId() {
            return id;
        }
    }
}



