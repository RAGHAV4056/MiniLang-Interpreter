package command;
import java.util.TreeMap;
import model.Variable;
import exception.InterpreterException;
public class DeleteCommand extends Command
	{private String variable;
     public DeleteCommand(String v)
     	{variable = v;}
    public void execute(TreeMap<String, Variable> variables) throws InterpreterException
    	{if(!variables.containsKey(variable))
            {throw new InterpreterException("Variable Not Found");}
         variables.remove(variable);
         System.out.println(variable + " Deleted Successfully");}}