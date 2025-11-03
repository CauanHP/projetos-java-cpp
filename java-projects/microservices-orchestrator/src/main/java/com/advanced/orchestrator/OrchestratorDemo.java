package com.advanced.orchestrator;

import java.net.InetSocketAddress;
import java.util.Arrays;
import java.util.List;
import java.util.concurrent.CompletableFuture;

/**
 * Demonstrates microservices orchestration
 */
public class OrchestratorDemo {
    public static void main(String[] args) throws Exception {
        ServiceRegistry registry = new ServiceRegistry();
        
        // Register services
        registry.register("user-service", 
            new ServiceRegistry.ServiceInstance("user-1", 
                new InetSocketAddress("localhost", 8001)));
        registry.register("order-service",
            new ServiceRegistry.ServiceInstance("order-1",
                new InetSocketAddress("localhost", 8002)));
        registry.register("payment-service",
            new ServiceRegistry.ServiceInstance("payment-1",
                new InetSocketAddress("localhost", 8003)));
        
        WorkflowOrchestrator orchestrator = new WorkflowOrchestrator(registry);
        
        // Create workflow
        List<WorkflowOrchestrator.WorkflowStep> steps = Arrays.asList(
            new WorkflowOrchestrator.WorkflowStep("step1", "FetchUser", "user-service"),
            new WorkflowOrchestrator.WorkflowStep("step2", "CreateOrder", "order-service"),
            new WorkflowOrchestrator.WorkflowStep("step3", "ProcessPayment", "payment-service")
        );
        
        WorkflowOrchestrator.Workflow workflow = 
            new WorkflowOrchestrator.Workflow(steps);
        
        // Execute workflow
        System.out.println("Executing workflow...\n");
        CompletableFuture<WorkflowOrchestrator.WorkflowResult> future = 
            orchestrator.execute(workflow);
        
        future.thenAccept(result -> {
            System.out.println("\n✓ Workflow completed:");
            System.out.println("Executed steps: " + result.getExecuted());
            System.out.println("Context: " + result.getContext().size() + " items");
        });
        
        future.get(); // Wait for completion
    }
}



