package command;
import java.util.TreeMap;
import model.Variable;
import exception.InterpreterException;
public class TypeCommand extends Command
	{private String variable;
     public TypeCommand(String v)
     	{variable = v;}
     public void execute(TreeMap<String, Variable> variables) throws InterpreterException
     	{if(!variables.containsKey(variable))
            {throw new InterpreterException("Variable Not Found");}
         Variable obj = variables.get(variable);
         System.out.println("\nVariable : " + variable);
         if(obj.datatype.equals("int"))
            {System.out.println("Datatype : Integer");}
         else if(obj.datatype.equals("float"))
            {System.out.println("Datatype : Float");}
         else if(obj.datatype.equals("bool"))
            {System.out.println("Datatype : Boolean");}
         else
            {System.out.println("Datatype : String");}}}