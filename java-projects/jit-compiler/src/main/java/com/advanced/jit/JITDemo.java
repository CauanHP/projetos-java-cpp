package com.advanced.jit;

/**
 * Demonstration of JIT compilation
 */
public class JITDemo {
    public static void main(String[] args) {
        JITCompiler jit = new JITCompiler();
        
        // Compile some methods
        AST expr1 = new AST.Add(
            new AST.Literal(10),
            new AST.Literal(20)
        );
        
        AST expr2 = new AST.Multiply(
            new AST.Literal(5),
            new AST.Literal(8)
        );
        
        // First compilation
        System.out.println("=== First Compilation ===");
        JITCompiler.CompiledMethod method1 = jit.compile("method1", expr1);
        System.out.println("Result: " + method1.invoke());
        System.out.println("Compile count: " + jit.getCompileCount());
        
        // Second compilation (different)
        System.out.println("\n=== Second Compilation ===");
        JITCompiler.CompiledMethod method2 = jit.compile("method2", expr2);
        System.out.println("Result: " + method2.invoke());
        System.out.println("Compile count: " + jit.getCompileCount());
        
        // Cached retrieval
        System.out.println("\n=== Cached Execution ===");
        JITCompiler.CompiledMethod cached1 = jit.compile("method1", expr1);
        System.out.println("Result: " + cached1.invoke());
        System.out.println("Compile count: " + jit.getCompileCount());
        System.out.println("Cache size: " + jit.getCacheSize());
    }
}



