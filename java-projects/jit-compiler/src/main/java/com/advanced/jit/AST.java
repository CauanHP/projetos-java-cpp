package com.advanced.jit;

/**
 * Abstract Syntax Tree nodes for expression evaluation
 */
public abstract class AST {
    public abstract int evaluate();
    
    public static class Literal extends AST {
        private final int value;
        
        public Literal(int value) {
            this.value = value;
        }
        
        @Override
        public int evaluate() {
            return value;
        }
    }
    
    public static class Add extends AST {
        private final AST left, right;
        
        public Add(AST left, AST right) {
            this.left = left;
            this.right = right;
        }
        
        @Override
        public int evaluate() {
            return left.evaluate() + right.evaluate();
        }
    }
    
    public static class Multiply extends AST {
        private final AST left, right;
        
        public Multiply(AST left, AST right) {
            this.left = left;
            this.right = right;
        }
        
        @Override
        public int evaluate() {
            return left.evaluate() * right.evaluate();
        }
    }
}



